////////////////////////////////////////////////////////////////////////////////
// O trabalho das ferramentas que rodam no conversor (--worker), com o palco e o progresso na ilha:
//   strip  "Limpar dados da foto": tira localização (GPS), câmera, datas e comentários. JPG, PNG e WebP
//          sem tocar na imagem (só os blocos de dados saem; a orientação fica); HEIC e TIFF são gravados
//          de novo sem os dados. Sai uma cópia ao lado: "foto (sem dados).jpg".
//   trim   "Cortar vídeo": os trechos, o giro, o recorte e o som escolhidos no cartão (g_opt.edit). MP4/MOV com H.264/HEVC e
//          AAC passam sem recodificar; o resto recodifica pela GPU (Transcode com o trecho).
// Incluído pelo lv-convert.cpp antes do ConvertOne.

struct StripReport {
    bool gps = false, camera = false, date = false, other = false;
};

void ParseExif(const unsigned char* p, size_t n, int& orientation, StripReport& rep) {
    if (n < 8 || !((p[0] == 'I' && p[1] == 'I') || (p[0] == 'M' && p[1] == 'M'))) return;
    const bool le = p[0] == 'I';
    auto u16 = [&](size_t at) -> unsigned { return at + 2 > n ? 0u : le ? p[at] | p[at + 1] << 8 : p[at] << 8 | p[at + 1]; };
    auto u32 = [&](size_t at) -> size_t {
        return at + 4 > n ? 0 : le ? size_t(p[at]) | size_t(p[at + 1]) << 8 | size_t(p[at + 2]) << 16 | size_t(p[at + 3]) << 24
                                   : size_t(p[at]) << 24 | size_t(p[at + 1]) << 16 | size_t(p[at + 2]) << 8 | size_t(p[at + 3]);
    };
    const size_t ifd = u32(4);
    if (!ifd || ifd + 2 > n) return;
    const unsigned count = u16(ifd);
    for (unsigned i = 0; i < count && i < 512; i++) {
        const size_t e = ifd + 2 + size_t(i) * 12;
        if (e + 12 > n) break;
        switch (u16(e)) {
            case 0x0112: orientation = int(u16(e + 8)); break;
            case 0x8825: rep.gps = true; break;
            case 0x010F:
            case 0x0110: rep.camera = true; break;
            case 0x0132:
            case 0x8769: rep.date = true; break;
            default: rep.other = true;
        }
    }
}

// EXIF mínimo: só a orientação (senão a foto deitada apareceria deitada).
std::string MiniExif(int orientation) {
    const unsigned char seg[] = {0xFF, 0xE1, 0x00, 34,   'E',  'x',  'i',  'f',  0, 0, 'I', 'I', 0x2A, 0x00, 0x08, 0x00,
                                 0x00, 0x00, 0x01, 0x00, 0x12, 0x01, 0x03, 0x00, 1, 0, 0,   0,   0,    0,    0,    0,
                                 0x00, 0x00, 0x00, 0x00};
    std::string s(reinterpret_cast<const char*>(seg), sizeof(seg));
    s[28] = char(orientation & 0xFF);
    return s;
}

bool StripJpeg(const std::string& in, std::string& out, StripReport& rep) {
    const auto* p = reinterpret_cast<const unsigned char*>(in.data());
    const size_t n = in.size();
    if (n < 4 || p[0] != 0xFF || p[1] != 0xD8) return false;
    std::string head("\xFF\xD8", 2), body;
    int orientation = 1;
    size_t pos = 2;
    while (pos + 4 <= n) {
        if (p[pos] != 0xFF) return false;
        const unsigned char m = p[pos + 1];
        if (m == 0xFF) {
            pos++;
            continue;
        }
        if (m == 0xD9) break;
        if (m == 0x01 || (m >= 0xD0 && m <= 0xD7)) {
            body.append(in, pos, 2);
            pos += 2;
            continue;
        }
        if (m == 0xDA) {
            // A imagem em si: até o fim (EOI). O que vier depois (imagens extras do celular, com dados
            // próprios) fica de fora.
            size_t end = n;
            for (size_t i = pos + 2; i + 1 < n; i++) {
                if (p[i] != 0xFF) continue;
                const unsigned char q = p[i + 1];
                if (q == 0xD9) {
                    end = i + 2;
                    break;
                }
            }
            body.append(in, pos, end - pos);
            if (end == n && (n < 2 || p[n - 2] != 0xFF || p[n - 1] != 0xD9)) body += "\xFF\xD9";
            pos = n;
            break;
        }
        const size_t len = size_t(p[pos + 2]) << 8 | p[pos + 3];
        if (len < 2 || pos + 2 + len > n) return false;
        const unsigned char* d = p + pos + 4;
        const size_t dn = len - 2;
        bool keep = true;
        if (m == 0xE1) {
            if (dn >= 6 && !memcmp(d, "Exif\0\0", 6)) ParseExif(d + 6, dn - 6, orientation, rep);
            else rep.other = true;  // XMP.
            keep = false;
        } else if (m == 0xE0) {
            keep = dn >= 5 && (!memcmp(d, "JFIF\0", 5) || !memcmp(d, "JFXX\0", 5));
        } else if (m == 0xE2) {
            keep = dn >= 12 && !memcmp(d, "ICC_PROFILE\0", 12);  // Cores; o resto (MPF, FlashPix) sai.
        } else if (m == 0xEE) {
            keep = true;  // Adobe: como ler as cores.
        } else if ((m >= 0xE3 && m <= 0xEF) || m == 0xFE) {
            keep = false;  // IPTC, Photoshop, comentários…
            rep.other = true;
        }
        if (keep) {
            if (m == 0xE0 && body.empty()) head.append(in, pos, 2 + len);
            else body.append(in, pos, 2 + len);
        }
        pos += 2 + len;
    }
    if (body.empty()) return false;
    out = head;
    if (orientation > 1 && orientation <= 8) out += MiniExif(orientation);
    out += body;
    return true;
}

bool StripPng(const std::string& in, std::string& out, StripReport& rep) {
    static const char sig[] = "\x89PNG\r\n\x1a\n";
    if (in.size() < 8 || memcmp(in.data(), sig, 8)) return false;
    out.assign(in, 0, 8);
    size_t pos = 8;
    while (pos + 12 <= in.size()) {
        const auto* p = reinterpret_cast<const unsigned char*>(in.data() + pos);
        const size_t len = size_t(p[0]) << 24 | size_t(p[1]) << 16 | size_t(p[2]) << 8 | p[3];
        if (pos + 12 + len > in.size()) return false;
        const std::string type(in, pos + 4, 4);
        if (type == "tEXt" || type == "zTXt" || type == "iTXt" || type == "eXIf" || type == "tIME") {
            (type == "tIME" ? rep.date : rep.other) = true;
        } else {
            out.append(in, pos, 12 + len);
        }
        pos += 12 + len;
        if (type == "IEND") break;
    }
    return true;
}

bool StripWebp(const std::string& in, std::string& out, StripReport& rep) {
    if (in.size() < 12 || memcmp(in.data(), "RIFF", 4) || memcmp(in.data() + 8, "WEBP", 4)) return false;
    out.assign(in, 0, 12);
    size_t pos = 12, vp8x = std::string::npos;
    while (pos + 8 <= in.size()) {
        const auto* p = reinterpret_cast<const unsigned char*>(in.data() + pos);
        const size_t len = size_t(p[4]) | size_t(p[5]) << 8 | size_t(p[6]) << 16 | size_t(p[7]) << 24;
        const size_t total = 8 + len + (len & 1);
        if (pos + 8 + len > in.size()) return false;
        const std::string tag(in, pos, 4);
        if (tag == "EXIF" || tag == "XMP ") {
            rep.other = true;
        } else {
            if (tag == "VP8X") vp8x = out.size();
            out.append(in, pos, std::min(total, in.size() - pos));
        }
        pos += total;
    }
    if (vp8x != std::string::npos && vp8x + 8 < out.size()) out[vp8x + 8] = char(out[vp8x + 8] & ~0x0C);  // Sem EXIF/XMP.
    const size_t riff = out.size() - 8;
    for (int i = 0; i < 4; i++) out[4 + i] = char((riff >> (8 * i)) & 0xFF);
    return true;
}

bool StripImage(Gpu& gpu, const std::wstring& in, std::vector<std::wstring>& select, std::wstring& err) {
    const std::wstring ext = ExtOf(in), dir = OutDir(in), stem = StemOf(in) + L" (sem dados)";
    const std::wstring out = Unique(dir, stem, PathFindExtensionW(in.c_str()));
    StripReport rep;
    if (ext == L".jpg" || ext == L".jpeg" || ext == L".jpe" || ext == L".jfif" || ext == L".png" || ext == L".webp") {
        std::string data, clean;
        if (!ReadAll(in, data)) {
            err = L"Não deu para ler o arquivo";
            return false;
        }
        const bool ok = ext == L".png" ? StripPng(data, clean, rep) : ext == L".webp" ? StripWebp(data, clean, rep)
                                                                                     : StripJpeg(data, clean, rep);
        if (!ok) {
            err = L"O arquivo não parece uma imagem válida";
            return false;
        }
        if (!WriteAll(out, clean.data(), clean.size())) {
            err = L"Não deu para gravar a cópia";
            return false;
        }
    } else {
        // HEIC, TIFF: gravados de novo (os codificadores do Windows não copiam os dados).
        if (!gpu.InitWic()) {
            err = L"WIC indisponível";
            return false;
        }
        Source s;
        if (!LoadImageFile(gpu, in, s, err)) return false;
        Pixels px;
        const bool tiff = ext == L".tif" || ext == L".tiff";
        if (!RenderSource(gpu, s, s.ow(), s.oh(), D2D1::RectF(0, 0, float(s.ow()), float(s.oh())), !tiff, px, err))
            return false;
        if (!EncodeToFile(gpu, px, tiff ? GUID_ContainerFormatTiff : GUID_ContainerFormatHeif, out, tiff && px.HasAlpha(), err))
            return false;
        rep.other = true;
    }
    Log(L"limpar: %ls (gps %d, câmera %d, data %d, outros %d)", NameOf(in).c_str(), rep.gps, rep.camera, rep.date, rep.other);
    select.push_back(out);
    return true;
}

// Corta sem recodificar: as amostras comprimidas passam do leitor para o gravador, trecho após trecho no
// mesmo arquivo. Cada trecho começa no quadro-chave anterior ao início e termina na última amostra que
// aparece antes do fim (e nas que ela usa de referência). Girar só muda a marca de giro do arquivo; sem som
// é não pôr a faixa de áudio.
bool RemuxRanges(const std::wstring& in, const std::wstring& out, const TrimEdit& e, size_t index, size_t total,
                 std::wstring& err) {
    HRESULT hr;
    ComPtr<IMFSourceReader> reader;
    if (FAILED(hr = MFCreateSourceReaderFromURL(in.c_str(), nullptr, &reader))) {
        err = HrText(hr);
        return false;
    }
    reader->SetStreamSelection(DWORD(MF_SOURCE_READER_ALL_STREAMS), FALSE);
    constexpr DWORD kNone = 0xFFFFFFFF;
    DWORD vIdx = kNone, aIdx = kNone;
    ComPtr<IMFMediaType> vt, at;
    for (DWORD i = 0; i < 64; i++) {
        ComPtr<IMFMediaType> nt;
        hr = reader->GetNativeMediaType(i, 0, &nt);
        if (hr == MF_E_INVALIDSTREAMNUMBER) break;
        if (FAILED(hr)) continue;
        GUID major{};
        nt->GetGUID(MF_MT_MAJOR_TYPE, &major);
        if (major == MFMediaType_Video && vIdx == kNone) vIdx = i, vt = nt;
        if (major == MFMediaType_Audio && aIdx == kNone) aIdx = i, at = nt;
    }
    if (vIdx == kNone) {
        err = L"O arquivo não tem vídeo";
        return false;
    }
    if (e.mute) aIdx = kNone;
    if (e.ranges.empty()) {
        err = L"Trecho vazio";
        return false;
    }
    ComPtr<IMFAttributes> wa;
    MFCreateAttributes(&wa, 2);
    wa->SetGUID(MF_TRANSCODE_CONTAINERTYPE, MFTranscodeContainerType_MPEG4);
    wa->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING, TRUE);
    ComPtr<IMFSinkWriter> writer;
    if (FAILED(hr = MFCreateSinkWriterFromURL(out.c_str(), nullptr, wa.Get(), &writer))) {
        err = HrText(hr);
        return false;
    }
    auto fail = [&](HRESULT why) {
        writer.Reset();
        reader.Reset();
        DeleteFileW(out.c_str());
        if (err.empty()) err = HrText(why);
        return false;
    };
    DWORD wv = kNone, wa2 = kNone;
    if (FAILED(hr = reader->SetCurrentMediaType(vIdx, nullptr, vt.Get()))) return fail(hr);
    ComPtr<IMFMediaType> wt;  // O tipo gravado: o mesmo, com o giro novo.
    MFCreateMediaType(&wt);
    vt->CopyAllItems(wt.Get());
    UINT32 rotation = 0;
    vt->GetUINT32(MF_MT_VIDEO_ROTATION, &rotation);
    const UINT32 newRot = (rotation + e.rotate) % 360;
    if (newRot) wt->SetUINT32(MF_MT_VIDEO_ROTATION, newRot);
    else wt->DeleteItem(MF_MT_VIDEO_ROTATION);
    if (FAILED(hr = writer->AddStream(wt.Get(), &wv)) || FAILED(hr = writer->SetInputMediaType(wv, wt.Get(), nullptr)))
        return fail(hr);
    if (aIdx != kNone) {
        if (FAILED(hr = reader->SetCurrentMediaType(aIdx, nullptr, at.Get())) || FAILED(hr = writer->AddStream(at.Get(), &wa2)) ||
            FAILED(hr = writer->SetInputMediaType(wa2, at.Get(), nullptr)))
            return fail(hr);
    }
    if (FAILED(hr = writer->BeginWriting())) return fail(hr);
    const LONGLONG span = std::max<LONGLONG>(1, e.Span());
    LONGLONG offset = 0, done = 0;  // Onde o trecho começa no arquivo novo; quanto dos trechos já foi.
    int frames = 0;
    for (size_t ri = 0; ri < e.ranges.size(); ri++) {
        const LONGLONG start = e.ranges[ri].first, end = e.ranges[ri].second;
        reader->SetStreamSelection(vIdx, TRUE);
        if (aIdx != kNone) reader->SetStreamSelection(aIdx, TRUE);
        Seek(reader.Get(), start);
        // `base`: quando o quadro-chave aparece; `shift`: quando ele é decodificado (antes, se há quadros B).
        // Tudo anda `shift` para trás: a ordem de decodificação continua crescente (sem dois quadros no
        // mesmo instante) e o áudio segue junto. Depois do primeiro trecho, `offset` põe este logo após o
        // anterior.
        LONGLONG base = -1, shift = 0, reach = offset;
        bool vEnd = false, aEnd = aIdx == kNone, tailMode = false;
        std::vector<std::pair<ComPtr<IMFSample>, LONGLONG>> waitingAudio, tail;
        auto write = [&](DWORD stream, IMFSample* s, LONGLONG ts) {
            const LONGLONG t2 = ts - shift + offset;
            s->SetSampleTime(t2);
            LONGLONG dur = 0;
            s->GetSampleDuration(&dur);
            reach = std::max(reach, t2 + dur);
            UINT64 dts = 0;
            if (SUCCEEDED(s->GetUINT64(MFSampleExtension_DecodeTimestamp, &dts)))
                s->SetUINT64(MFSampleExtension_DecodeTimestamp, UINT64(std::max<LONGLONG>(0, LONGLONG(dts) - shift + offset)));
            return writer->WriteSample(stream, s);
        };
        auto flushTail = [&]() -> HRESULT {
            size_t last = 0;
            for (size_t i = 0; i < tail.size(); i++)
                if (tail[i].second < end) last = i + 1;
            for (size_t i = 0; i < last; i++)
                if (HRESULT h = write(wv, tail[i].first.Get(), tail[i].second); FAILED(h)) return h;
            tail.clear();
            return S_OK;
        };
        while (!(vEnd && aEnd)) {
            if (g.cancel) return fail(E_ABORT);
            DWORD si = 0, flags = 0;
            LONGLONG ts = 0;
            ComPtr<IMFSample> sample;
            if (FAILED(hr = reader->ReadSample(DWORD(MF_SOURCE_READER_ANY_STREAM), 0, &si, &flags, &ts, &sample))) return fail(hr);
            if (flags & MF_SOURCE_READERF_ERROR) return fail(E_FAIL);
            const bool isVideo = si == vIdx;
            if (flags & MF_SOURCE_READERF_ENDOFSTREAM) {
                if (isVideo && !vEnd) {
                    if (FAILED(hr = flushTail())) return fail(hr);
                    vEnd = true;
                } else if (!isVideo) {
                    aEnd = true;
                }
                continue;
            }
            if (!sample) continue;
            if (isVideo) {
                if (vEnd) continue;
                if (base < 0) {
                    base = ts;  // O quadro-chave em que o trecho começa de fato.
                    UINT64 dts = 0;
                    shift = SUCCEEDED(sample->GetUINT64(MFSampleExtension_DecodeTimestamp, &dts)) ? std::min(base, LONGLONG(dts))
                                                                                                   : base;
                    for (auto& [s, t0] : waitingAudio)
                        if (t0 >= base && t0 < end && FAILED(hr = write(wa2, s.Get(), t0))) return fail(hr);
                    waitingAudio.clear();
                }
                if (ts < base) continue;
                if (!tailMode && ts >= end) tailMode = true;
                if (tailMode) {
                    tail.push_back({sample, ts});
                    const bool key = MFGetAttributeUINT32(sample.Get(), MFSampleExtension_CleanPoint, 0) != 0;
                    if (key || tail.size() > 240) {
                        if (FAILED(hr = flushTail())) return fail(hr);
                        vEnd = true;
                        reader->SetStreamSelection(vIdx, FALSE);
                    }
                    continue;
                }
                if (FAILED(hr = write(wv, sample.Get(), ts))) return fail(hr);
                frames++;
            } else {
                if (aEnd) continue;
                if (base < 0) {
                    waitingAudio.push_back({sample, ts});
                    continue;
                }
                if (ts < base) continue;
                if (ts >= end) {
                    aEnd = true;
                    reader->SetStreamSelection(aIdx, FALSE);
                    continue;
                }
                if (FAILED(hr = write(wa2, sample.Get(), ts))) return fail(hr);
            }
            g.progress = (double(index) + std::clamp(double(done + ts - start) / double(span), 0.0, 1.0)) / double(total);
        }
        Log(L"cortar: trecho %zu começa em %.2f s (pedido %.2f s), vai até %.2f s no arquivo novo", ri + 1, base / 1e7,
            start / 1e7, reach / 1e7);
        offset = reach;
        done += end - start;
    }
    if (!frames) return fail(E_FAIL);
    if (FAILED(hr = writer->Finalize())) return fail(hr);
    Log(L"cortar: %d quadros sem recodificar, %zu trecho(s), giro %u, som %d", frames, e.ranges.size(), newRot, aIdx != kNone);
    return true;
}

bool TrimVideo(const std::wstring& in, const std::wstring& out, const TrimEdit& e, size_t index, size_t total,
               std::wstring& err) {
    if (e.ranges.empty()) {
        err = L"Trecho vazio";
        return false;
    }
    const std::wstring ext = ExtOf(in);
    // Recortar a imagem obriga a recodificar; o resto passa sem recodificar quando o formato deixa.
    if ((ext == L".mp4" || ext == L".m4v" || ext == L".mov") && e.crop.Full() && RemuxRanges(in, out, e, index, total, err))
        return true;
    if (g.cancel) return false;
    Log(L"cortar: recodificando (%ls)", err.empty() ? L"formato ou recorte" : err.c_str());
    err.clear();
    DeleteFileW(out.c_str());
    // LVCONVERT_SOFT=1 (testes): sem a GPU, como num PC sem decodificador de vídeo.
    const bool soft = GetEnvironmentVariableW(L"LVCONVERT_SOFT", nullptr, 0) > 0;
    Media r = soft ? Media::Retry : Transcode(in, L"mp4", out, true, index, total, err, &e);
    if (r == Media::Retry && !g.cancel) {
        err.clear();
        r = Transcode(in, L"mp4", out, false, index, total, err, &e);
    }
    return r == Media::Ok;
}

////////////////////////////////////////////////////////////////////////////////
// "Juntar vídeos" (destino `vidmerge`, 2+ vídeos): um após o outro, em ordem de nome (como o Explorer
// ordena), num "<primeiro> (juntos).mp4". Sem recodificar quando todos são MP4/MOV com o mesmo codec,
// tamanho, cabeçalho (SPS/PPS) e áudio; senão recodifica tudo em H.264 (GPU) no tamanho do primeiro (os
// outros cabem com faixas, sem esticar) e o áudio em AAC 48 kHz estéreo.

GUID MajorOf(IMFMediaType* t) {
    GUID g{};
    if (t) t->GetGUID(MF_MT_MAJOR_TYPE, &g);
    return g;
}

struct MergeInput {
    std::wstring path;
    MediaInfo mi;
    ComPtr<IMFMediaType> vt, at;  // Tipos nativos.
};

bool SameBlob(IMFMediaType* a, IMFMediaType* b, const GUID& key) {
    UINT32 na = 0, nb = 0;
    const bool ha = SUCCEEDED(a->GetBlobSize(key, &na)), hb = SUCCEEDED(b->GetBlobSize(key, &nb));
    if (ha != hb || na != nb) return false;
    if (!ha) return true;
    std::vector<UINT8> x(na), y(nb);
    a->GetBlob(key, x.data(), na, nullptr);
    b->GetBlob(key, y.data(), nb, nullptr);
    return x == y;
}

bool ProbeMerge(const std::wstring& path, MergeInput& m) {
    m.path = path;
    if (!ProbeMedia(path, m.mi) || !m.mi.video) return false;
    ComPtr<IMFSourceReader> r;
    if (FAILED(MFCreateSourceReaderFromURL(path.c_str(), nullptr, &r))) return false;
    r->GetNativeMediaType(DWORD(MF_SOURCE_READER_FIRST_VIDEO_STREAM), 0, &m.vt);
    r->GetNativeMediaType(DWORD(MF_SOURCE_READER_FIRST_AUDIO_STREAM), 0, &m.at);
    return m.vt != nullptr;
}

bool CanRemuxAll(const std::vector<MergeInput>& in) {
    const MergeInput& a = in[0];
    if (a.mi.vsub != MFVideoFormat_H264 && a.mi.vsub != MFVideoFormat_HEVC) return false;
    for (const auto& b : in) {
        const std::wstring ext = ExtOf(b.path);
        if (ext != L".mp4" && ext != L".m4v" && ext != L".mov") return false;
        if (b.mi.vsub != a.mi.vsub || b.mi.w != a.mi.w || b.mi.h != a.mi.h || b.mi.rotation != a.mi.rotation) return false;
        if (!SameBlob(a.vt.Get(), b.vt.Get(), MF_MT_MPEG_SEQUENCE_HEADER)) return false;
        if ((a.at != nullptr) != (b.at != nullptr)) return false;
        if (a.at) {
            if (b.mi.asub != MFAudioFormat_AAC || a.mi.asub != MFAudioFormat_AAC || b.mi.aRate != a.mi.aRate ||
                b.mi.aChannels != a.mi.aChannels || !SameBlob(a.at.Get(), b.at.Get(), MF_MT_USER_DATA))
                return false;
        }
    }
    return true;
}

// Sem recodificar: as amostras de cada arquivo, deslocadas para depois do anterior.
bool MergeRemux(const std::vector<MergeInput>& in, const std::wstring& out, LONGLONG totalDur, std::wstring& err) {
    HRESULT hr;
    ComPtr<IMFAttributes> wa;
    MFCreateAttributes(&wa, 2);
    wa->SetGUID(MF_TRANSCODE_CONTAINERTYPE, MFTranscodeContainerType_MPEG4);
    wa->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING, TRUE);
    ComPtr<IMFSinkWriter> writer;
    if (FAILED(hr = MFCreateSinkWriterFromURL(out.c_str(), nullptr, wa.Get(), &writer))) {
        err = HrText(hr);
        return false;
    }
    auto fail = [&](HRESULT why) {
        writer.Reset();
        DeleteFileW(out.c_str());
        if (err.empty()) err = HrText(why);
        return false;
    };
    constexpr DWORD kNone = 0xFFFFFFFF;
    DWORD wv = kNone, wa2 = kNone;
    if (FAILED(hr = writer->AddStream(in[0].vt.Get(), &wv)) || FAILED(hr = writer->SetInputMediaType(wv, in[0].vt.Get(), nullptr)))
        return fail(hr);
    if (in[0].at && (FAILED(hr = writer->AddStream(in[0].at.Get(), &wa2)) ||
                     FAILED(hr = writer->SetInputMediaType(wa2, in[0].at.Get(), nullptr))))
        return fail(hr);
    if (FAILED(hr = writer->BeginWriting())) return fail(hr);
    LONGLONG offset = 0, reach = 0, done = 0;
    for (const auto& f : in) {
        ComPtr<IMFSourceReader> r;
        if (FAILED(hr = MFCreateSourceReaderFromURL(f.path.c_str(), nullptr, &r))) return fail(hr);
        const DWORD vs = DWORD(MF_SOURCE_READER_FIRST_VIDEO_STREAM), as = DWORD(MF_SOURCE_READER_FIRST_AUDIO_STREAM);
        r->SetStreamSelection(DWORD(MF_SOURCE_READER_ALL_STREAMS), FALSE);
        r->SetStreamSelection(vs, TRUE);
        r->SetCurrentMediaType(vs, nullptr, f.vt.Get());
        if (wa2 != kNone) {
            r->SetStreamSelection(as, TRUE);
            r->SetCurrentMediaType(as, nullptr, f.at.Get());
        }
        // A ordem de decodificação começa antes do zero quando há quadros B: o arquivo anda esse tanto a mais
        // para frente, senão a decodificação voltaria no tempo na emenda.
        LONGLONG lead = -1;
        std::vector<std::pair<ComPtr<IMFSample>, LONGLONG>> waiting;
        auto write = [&](DWORD stream, IMFSample* s, LONGLONG ts) {
            const LONGLONG t2 = ts + offset + lead;
            s->SetSampleTime(t2);
            LONGLONG dur = 0;
            s->GetSampleDuration(&dur);
            reach = std::max(reach, t2 + dur);
            UINT64 dts = 0;
            if (SUCCEEDED(s->GetUINT64(MFSampleExtension_DecodeTimestamp, &dts)))
                s->SetUINT64(MFSampleExtension_DecodeTimestamp, UINT64(std::max<LONGLONG>(0, LONGLONG(dts) + offset + lead)));
            return writer->WriteSample(stream, s);
        };
        bool vEnd = false, aEnd = wa2 == kNone;
        while (!(vEnd && aEnd)) {
            if (g.cancel) return fail(E_ABORT);
            DWORD si = 0, flags = 0;
            LONGLONG ts = 0;
            ComPtr<IMFSample> s;
            if (FAILED(hr = r->ReadSample(DWORD(MF_SOURCE_READER_ANY_STREAM), 0, &si, &flags, &ts, &s))) return fail(hr);
            if (flags & MF_SOURCE_READERF_ERROR) return fail(E_FAIL);
            ComPtr<IMFMediaType> nt;
            const bool isVideo = SUCCEEDED(r->GetCurrentMediaType(si, &nt)) && MajorOf(nt.Get()) == MFMediaType_Video;
            if (flags & MF_SOURCE_READERF_ENDOFSTREAM) {
                (isVideo ? vEnd : aEnd) = true;
                continue;
            }
            if (!s) continue;
            if (isVideo) {
                if (lead < 0) {
                    UINT64 dts = 0;
                    lead = SUCCEEDED(s->GetUINT64(MFSampleExtension_DecodeTimestamp, &dts)) && LONGLONG(dts) < 0 ? -LONGLONG(dts) : 0;
                    for (auto& [w, t0] : waiting)
                        if (FAILED(hr = write(wa2, w.Get(), t0))) return fail(hr);
                    waiting.clear();
                }
                if (FAILED(hr = write(wv, s.Get(), ts))) return fail(hr);
            } else if (lead < 0) {
                waiting.push_back({s, ts});
            } else if (FAILED(hr = write(wa2, s.Get(), ts))) {
                return fail(hr);
            }
            g.progress = std::clamp(double(done + ts) / double(std::max<LONGLONG>(1, totalDur)), 0.0, 1.0);
        }
        offset = reach;
        done += f.mi.duration;
        Log(L"juntar: %ls até %.2f s (sem recodificar)", NameOf(f.path).c_str(), reach / 1e7);
    }
    if (FAILED(hr = writer->Finalize())) return fail(hr);
    return true;
}

// Recodificando: um gravador e um leitor por arquivo, todos entregando NV12 no mesmo tamanho (o processador
// do leitor encaixa com faixas) e PCM 48 kHz estéreo.
Media MergeEncode(const std::vector<MergeInput>& in, const std::wstring& out, bool hardware, LONGLONG totalDur,
                  std::wstring& err) {
    const Media soft = hardware ? Media::Retry : Media::Fail;
    HRESULT hr;
    ComPtr<IMFDXGIDeviceManager> manager = hardware ? MakeVideoManager() : nullptr;
    if (hardware && !manager) {
        err = L"Sem dispositivo de vídeo da GPU";
        return Media::Retry;
    }
    const MergeInput& first = in[0];
    const UINT32 W = std::max<UINT32>(2, first.mi.DispW() & ~1u), H = std::max<UINT32>(2, first.mi.DispH() & ~1u);
    const double fps = first.mi.fps > 0 ? first.mi.fps : 30;
    bool anyAudio = false;
    for (const auto& f : in) anyAudio = anyAudio || f.mi.audio;
    ComPtr<IMFAttributes> wa;
    MFCreateAttributes(&wa, 4);
    wa->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, hardware);
    wa->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING, TRUE);
    wa->SetGUID(MF_TRANSCODE_CONTAINERTYPE, MFTranscodeContainerType_MPEG4);
    if (manager) wa->SetUnknown(MF_SINK_WRITER_D3D_MANAGER, manager.Get());
    ComPtr<IMFSinkWriter> writer;
    if (FAILED(hr = MFCreateSinkWriterFromURL(out.c_str(), nullptr, wa.Get(), &writer))) {
        err = HrText(hr);
        return Media::Fail;
    }
    auto fail = [&](Media m, HRESULT why) {
        writer.Reset();
        DeleteFileW(out.c_str());
        if (err.empty()) err = HrText(why);
        if (m == Media::Retry) Log(L"juntar: a GPU falhou (%ls); de novo sem ela", err.c_str());
        return m;
    };
    constexpr DWORD kNone = 0xFFFFFFFF;
    DWORD wv = kNone, wau = kNone;
    ComPtr<IMFMediaType> vIn, aIn;
    // Um leitor por vez (vários abertos juntos esgotam as superfícies da GPU), todos entregando o mesmo NV12.
    auto openReader = [&](const MergeInput& f, ComPtr<IMFSourceReader>& r, bool& a) -> HRESULT {
        ComPtr<IMFAttributes> ra;
        MFCreateAttributes(&ra, 3);
        ra->SetUINT32(MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING, TRUE);
        ra->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, hardware);
        if (manager) ra->SetUnknown(MF_SOURCE_READER_D3D_MANAGER, manager.Get());
        HRESULT h2;
        if (FAILED(h2 = MFCreateSourceReaderFromURL(f.path.c_str(), ra.Get(), &r))) {
            err = NameOf(f.path) + L": " + HrText(h2);
            return h2;
        }
        const DWORD vs = DWORD(MF_SOURCE_READER_FIRST_VIDEO_STREAM), as = DWORD(MF_SOURCE_READER_FIRST_AUDIO_STREAM);
        r->SetStreamSelection(DWORD(MF_SOURCE_READER_ALL_STREAMS), FALSE);
        r->SetStreamSelection(vs, TRUE);
        ComPtr<IMFMediaType> extra, cur;
        MFCreateMediaType(&extra);
        MFSetAttributeRatio(extra.Get(), MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
        extra->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
        UINT32 ow = 0, oh = 0, left = 0;
        if (!AskUpright(r.Get(), vs, MFVideoFormat_NV12, W, H, f.mi.rotation, extra.Get(), ow, oh, left, &cur) || ow != W ||
            oh != H || left) {
            err = NameOf(f.path) + L": o processador de vídeo não entregou " + std::to_wstring(W) + L"x" + std::to_wstring(H);
            return E_FAIL;
        }
        if (!vIn) vIn = cur;
        a = false;
        if (anyAudio && f.mi.audio) {
            r->SetStreamSelection(as, TRUE);
            ComPtr<IMFMediaType> pcm = PcmType(48000, 2);
            a = SUCCEEDED(r->SetCurrentMediaType(as, nullptr, pcm.Get()));
            if (!a) {
                r->SetStreamSelection(as, FALSE);
                Log(L"juntar: %ls sem som (o leitor não converte para 48 kHz estéreo)", NameOf(f.path).c_str());
            }
        }
        return S_OK;
    };
    ComPtr<IMFSourceReader> reader;
    bool readerAudio = false;
    if (FAILED(hr = openReader(first, reader, readerAudio))) return fail(hr == E_FAIL ? soft : Media::Fail, hr);
    {
        UINT32 src = 0;
        if (first.vt) src = MFGetAttributeUINT32(first.vt.Get(), MF_MT_AVG_BITRATE, 0);
        double rate = double(W) * H * fps * g_opt.videoFactor;
        if (src) rate = std::max(rate, double(src));
        rate = std::clamp(rate, 2e6, 120e6);
        ComPtr<IMFMediaType> ot;
        MFCreateMediaType(&ot);
        ot->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
        ot->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_H264);
        MFSetAttributeSize(ot.Get(), MF_MT_FRAME_SIZE, W, H);
        UINT32 fn = 30, fd = 1;
        if (first.vt) MFGetAttributeRatio(first.vt.Get(), MF_MT_FRAME_RATE, &fn, &fd);
        if (!fn || !fd) fn = 30, fd = 1;
        MFSetAttributeRatio(ot.Get(), MF_MT_FRAME_RATE, fn, fd);
        MFSetAttributeRatio(ot.Get(), MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
        ot->SetUINT32(MF_MT_AVG_BITRATE, UINT32(rate));
        ot->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
        ot->SetUINT32(MF_MT_MPEG2_PROFILE, eAVEncH264VProfile_High);
        ot->SetUINT32(MF_MT_VIDEO_PRIMARIES, MFVideoPrimaries_BT709);
        ot->SetUINT32(MF_MT_TRANSFER_FUNCTION, MFVideoTransFunc_709);
        ot->SetUINT32(MF_MT_YUV_MATRIX, MFVideoTransferMatrix_BT709);
        ot->SetUINT32(MF_MT_VIDEO_NOMINAL_RANGE, MFNominalRange_16_235);
        if (FAILED(hr = writer->AddStream(ot.Get(), &wv)) || FAILED(hr = writer->SetInputMediaType(wv, vIn.Get(), nullptr)))
            return fail(soft, hr);
        Log(L"juntar: recodificando em %ux%u %.2f fps, %u bps, gpu=%d", W, H, fps, UINT32(rate), hardware);
    }
    if (anyAudio) {
        ComPtr<IMFMediaType> ot;
        if (!PickAudio(MFAudioFormat_AAC, 48000, 2, ot)) {
            err = L"Codificador de áudio indisponível";
            return fail(Media::Fail, E_FAIL);
        }
        aIn = PcmType(48000, 2);
        if (FAILED(hr = writer->AddStream(ot.Get(), &wau)) || FAILED(hr = writer->SetInputMediaType(wau, aIn.Get(), nullptr)))
            return fail(Media::Fail, hr);
    }
    if (FAILED(hr = writer->BeginWriting())) return fail(soft, hr);
    // Silêncio onde um arquivo não tem som (ou o som acaba antes da imagem), para o som dos outros não andar.
    LONGLONG aReach = 0;
    auto silence = [&](LONGLONG until) -> HRESULT {
        while (wau != kNone && until - aReach > 10000) {  // Mais de 1 ms.
            const LONGLONG span = std::min<LONGLONG>(until - aReach, 1000000);  // Até 100 ms por amostra.
            const DWORD frames = DWORD(span * 48000 / 10000000);
            if (!frames) break;
            ComPtr<IMFMediaBuffer> buf;
            ComPtr<IMFSample> z;
            BYTE* p = nullptr;
            HRESULT h2;
            if (FAILED(h2 = MFCreateMemoryBuffer(frames * 4, &buf)) || FAILED(h2 = buf->Lock(&p, nullptr, nullptr))) return h2;
            memset(p, 0, frames * 4);
            buf->Unlock();
            buf->SetCurrentLength(frames * 4);
            if (FAILED(h2 = MFCreateSample(&z)) || FAILED(h2 = z->AddBuffer(buf.Get()))) return h2;
            const LONGLONG d = LONGLONG(frames) * 10000000 / 48000;
            z->SetSampleTime(aReach);
            z->SetSampleDuration(d);
            if (FAILED(h2 = writer->WriteSample(wau, z.Get()))) return h2;
            aReach += d;
        }
        return S_OK;
    };
    LONGLONG offset = 0, reach = 0, done = 0;
    for (size_t i = 0; i < in.size(); i++) {
        if (i && FAILED(hr = openReader(in[i], reader, readerAudio))) return fail(hr == E_FAIL ? soft : Media::Fail, hr);
        IMFSourceReader* r = reader.Get();
        bool vEnd = false, aEnd = !readerAudio;
        int emptyWaits = 0;
        while (!(vEnd && aEnd)) {
            if (g.cancel) return fail(Media::Fail, E_ABORT);
            DWORD si = 0, flags = 0;
            LONGLONG ts = 0;
            ComPtr<IMFSample> s;
            hr = r->ReadSample(DWORD(MF_SOURCE_READER_ANY_STREAM), 0, &si, &flags, &ts, &s);
            if (hr == MF_E_SAMPLEALLOCATOR_EMPTY && emptyWaits < 2000) {
                // O codificador ainda segura as superfícies do leitor: espera ele soltar.
                emptyWaits++;
                Sleep(1);
                continue;
            }
            if (FAILED(hr)) return fail(soft, hr);
            emptyWaits = 0;
            if (flags & MF_SOURCE_READERF_ERROR) return fail(soft, E_FAIL);
            ComPtr<IMFMediaType> nt;
            const bool isVideo = SUCCEEDED(r->GetCurrentMediaType(si, &nt)) && MajorOf(nt.Get()) == MFMediaType_Video;
            if (flags & MF_SOURCE_READERF_ENDOFSTREAM) {
                (isVideo ? vEnd : aEnd) = true;
                continue;
            }
            if (!s) continue;
            const LONGLONG t2 = std::max<LONGLONG>(0, ts) + offset;
            s->SetSampleTime(t2);
            LONGLONG dur = 0;
            s->GetSampleDuration(&dur);
            if (isVideo) {
                reach = std::max(reach, t2 + dur);
            } else {
                if (t2 > aReach && FAILED(hr = silence(t2))) return fail(Media::Fail, hr);
                aReach = std::max(aReach, t2 + dur);
            }
            if (FAILED(hr = writer->WriteSample(isVideo ? wv : wau, s.Get()))) {
                err = (isVideo ? L"gravar vídeo: " : L"gravar áudio: ") + HrText(hr);
                return fail(soft, hr);
            }
            // Arquivo sem som: o silêncio vai junto com cada quadro. O MP4 intercala som e imagem; sem som
            // chegando, o gravador segura os quadros (as superfícies da GPU) e o leitor para.
            if (isVideo && !readerAudio && FAILED(hr = silence(reach))) return fail(Media::Fail, hr);
            g.progress = std::clamp(double(done + ts) / double(std::max<LONGLONG>(1, totalDur)), 0.0, 1.0);
        }
        reader.Reset();
        if (FAILED(hr = silence(reach))) return fail(Media::Fail, hr);
        offset = std::max(reach, aReach);
        done += in[i].mi.duration;
        Log(L"juntar: %ls até %.2f s (som até %.2f s)", NameOf(in[i].path).c_str(), reach / 1e7, aReach / 1e7);
    }
    if (FAILED(hr = writer->Finalize())) return fail(soft, hr);
    return Media::Ok;
}

bool MergeVideos(std::vector<std::wstring> files, std::wstring& out, std::wstring& err) {
    std::sort(files.begin(), files.end(),
              [](const std::wstring& a, const std::wstring& b) { return StrCmpLogicalW(NameOf(a).c_str(), NameOf(b).c_str()) < 0; });
    std::vector<MergeInput> in(files.size());
    LONGLONG total = 0;
    for (size_t i = 0; i < files.size(); i++) {
        if (!ProbeMerge(files[i], in[i])) {
            err = NameOf(files[i]) + L": o Windows não lê este vídeo";
            return false;
        }
        total += in[i].mi.duration;
    }
    if (in.size() < 2) {
        err = L"Escolha dois vídeos ou mais";
        return false;
    }
    g.creep = false;
    out = Unique(OutDir(files[0]), StemOf(files[0]) + L" (juntos)", L".mp4");
    if (CanRemuxAll(in)) {
        if (MergeRemux(in, out, total, err)) return true;
        if (g.cancel) return false;
        Log(L"juntar: sem recodificar falhou (%ls); recodificando", err.c_str());
        err.clear();
    }
    Media r = MergeEncode(in, out, true, total, err);
    if (r == Media::Retry && !g.cancel) {
        err.clear();
        r = MergeEncode(in, out, false, total, err);
    }
    return r == Media::Ok;
}

////////////////////////////////////////////////////////////////////////////////
// "Marca d'água…" (destino `mark`): texto com sombra suave num dos 9 lugares e/ou uma borda em volta.
// RenderMarked desenha tudo; o cartão usa a mesma função na prévia, então a prévia é o resultado.

IDWriteFactory* MarkWrite() {
    static ComPtr<IDWriteFactory> f = [] {
        ComPtr<IDWriteFactory> w;
        DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(w.GetAddressOf()));
        return w;
    }();
    return f.Get();
}

// A borda (em px) de uma imagem w×h.
UINT32 MarkBorderPx(UINT32 w, UINT32 h, const MarkEdit& m) {
    return m.border ? std::max<UINT32>(1, UINT32(std::lround(std::min(w, h) * m.BorderK()))) : 0;
}

// O texto da marca numa lista de comandos (em coordenadas do alvo, sem transformação), para a sombra.
// `img` é o retângulo da imagem (sem a borda). Chamar fora de BeginDraw.
HRESULT MarkTextList(ID2D1DeviceContext* dc, D2D1_RECT_F img, const MarkEdit& m, ComPtr<ID2D1CommandList>& out,
                     float& fontSize) {
    out.Reset();
    fontSize = 0;
    const float iw = img.right - img.left, ih = img.bottom - img.top, unit = std::min(iw, ih);
    if (m.text.empty() || unit <= 4) return S_OK;
    IDWriteFactory* dw = MarkWrite();
    const float k = m.size == 0 ? 0.035f : m.size == 1 ? 0.05f : 0.075f;
    fontSize = std::max(4.0f, unit * k);
    const float margin = unit * 0.03f, maxW = std::max(8.0f, iw - 2 * margin);
    ComPtr<IDWriteTextFormat> fmt;
    ComPtr<IDWriteTextLayout> layout;
    DWRITE_TEXT_METRICS tm{};
    HRESULT hr = E_FAIL;
    for (int pass = 0; pass < 2; pass++) {
        fmt.Reset();
        layout.Reset();
        if (!dw || FAILED(hr = dw->CreateTextFormat(L"Segoe UI Variable Display", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                                    DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, fontSize, L"",
                                                    &fmt)))
            return dw ? hr : E_FAIL;
        fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        if (FAILED(hr = dw->CreateTextLayout(m.text.c_str(), UINT32(m.text.size()), fmt.Get(), 1e6f, 1e6f, &layout))) return hr;
        layout->GetMetrics(&tm);
        if (tm.widthIncludingTrailingWhitespace <= maxW) break;
        fontSize *= maxW / tm.widthIncludingTrailingWhitespace;  // Não cabe: menor, numa linha só.
    }
    const float tw = tm.widthIncludingTrailingWhitespace, th = tm.height;
    const int col = m.pos % 3, row = m.pos / 3;
    const float x = col == 0 ? img.left + margin : col == 1 ? (img.left + img.right - tw) / 2 : img.right - margin - tw;
    const float y = row == 0 ? img.top + margin : row == 1 ? (img.top + img.bottom - th) / 2 : img.bottom - margin - th;
    ComPtr<ID2D1SolidColorBrush> ink;
    ComPtr<ID2D1CommandList> cl;
    if (FAILED(hr = dc->CreateCommandList(&cl)) ||
        FAILED(hr = dc->CreateSolidColorBrush(m.ink ? D2D1::ColorF(0, 0, 0, 1) : D2D1::ColorF(1, 1, 1, 1), &ink)))
        return hr;
    ComPtr<ID2D1Image> old;
    dc->GetTarget(&old);
    D2D1::Matrix3x2F keep;
    dc->GetTransform(&keep);
    dc->SetTarget(cl.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    dc->DrawTextLayout({x, y}, layout.Get(), ink.Get(), D2D1_DRAW_TEXT_OPTIONS_NONE);
    hr = dc->EndDraw();
    dc->SetTransform(keep);
    dc->SetTarget(old.Get());
    if (FAILED(hr) || FAILED(hr = cl->Close())) return hr;
    out = cl;
    return S_OK;
}

// Desenha (dentro de BeginDraw, na transformação atual) a borda em volta de `img` até `all`, a imagem
// (`image`; nula: nada) e o texto com sombra suave. `shadow` guarda o efeito entre chamadas.
void DrawMarked(ID2D1DeviceContext* dc, ID2D1Bitmap* image, D2D1_RECT_F img, D2D1_RECT_F all, const MarkEdit& m,
                ID2D1CommandList* text, float fontSize, ComPtr<ID2D1Effect>& shadow, float imageAlpha = 1) {
    if (m.border) {
        // Um anel (o todo menos a imagem), uma primitiva só: sem emendas nos cantos, e o miolo não fica com a
        // cor da borda por baixo de uma imagem transparente.
        ComPtr<ID2D1Factory> f;
        dc->GetFactory(&f);
        ComPtr<ID2D1RectangleGeometry> outer, inner;
        ComPtr<ID2D1GeometryGroup> ring;
        ID2D1Geometry* parts[2] = {nullptr, nullptr};
        ComPtr<ID2D1SolidColorBrush> brush;
        const UINT32 bc = m.BorderRgb();
        if (SUCCEEDED(f->CreateRectangleGeometry(all, &outer)) && SUCCEEDED(f->CreateRectangleGeometry(img, &inner))) {
            parts[0] = outer.Get();
            parts[1] = inner.Get();
            if (SUCCEEDED(f->CreateGeometryGroup(D2D1_FILL_MODE_ALTERNATE, parts, 2, &ring)) &&
                SUCCEEDED(dc->CreateSolidColorBrush(
                    D2D1::ColorF(((bc >> 16) & 255) / 255.0f, ((bc >> 8) & 255) / 255.0f, (bc & 255) / 255.0f, 1), &brush)))
                dc->FillGeometry(ring.Get(), brush.Get());
        }
    }
    if (image) dc->DrawBitmap(image, img, imageAlpha, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC, nullptr, nullptr);
    if (!text) return;
    dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                         D2D1::IdentityMatrix(), m.opacity / 100.0f * imageAlpha, nullptr,
                                         D2D1_LAYER_OPTIONS1_NONE),
                  nullptr);
    if (!shadow && SUCCEEDED(dc->CreateEffect(CLSID_D2D1Shadow, &shadow)))
        shadow->SetValue(D2D1_SHADOW_PROP_OPTIMIZATION, static_cast<UINT32>(2) /* quality */);
    if (shadow) {
        // Texto branco: sombra preta suave embaixo; preto: um halo branco leve. Lê em qualquer fundo.
        shadow->SetInput(0, text);
        shadow->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, std::max(0.6f, fontSize * 0.06f));
        shadow->SetValue(D2D1_SHADOW_PROP_COLOR, m.ink ? D2D1::Vector4F(1, 1, 1, 0.45f) : D2D1::Vector4F(0, 0, 0, 0.55f));
        dc->DrawImage(shadow.Get(), D2D1::Point2F(0, m.ink ? 0 : std::max(0.5f, fontSize * 0.035f)));
        shadow->SetInput(0, nullptr);
    }
    dc->DrawImage(text);
    dc->PopLayer();
}

// O formato de saída: o mesmo, quando o Windows grava nele (WebP, GIF e ICO viram PNG; o resto, JPG).
std::wstring MarkExt(const std::wstring& in, GUID* container = nullptr) {
    const std::wstring e = ExtOf(in);
    GUID c = GUID_ContainerFormatJpeg;
    std::wstring ext = L".jpg";
    if (e == L".png" || e == L".gif" || e == L".ico" || e == L".webp") c = GUID_ContainerFormatPng, ext = L".png";
    else if (e == L".bmp" || e == L".dib") c = GUID_ContainerFormatBmp, ext = L".bmp";
    else if (e == L".tif" || e == L".tiff") c = GUID_ContainerFormatTiff, ext = L".tiff";
    else if (e == L".heic" || e == L".heif") c = GUID_ContainerFormatHeif, ext = L".heic";
    if (container) *container = c;
    return ext;
}

bool MarkImage(Gpu& gpu, const std::wstring& in, const MarkEdit& m, std::vector<std::wstring>& select, std::wstring& err) {
    if (!gpu.Init()) {
        err = L"Não deu para usar a placa de vídeo";
        return false;
    }
    Source s;
    if (!LoadImageFile(gpu, in, s, err)) return false;
    GUID c{};
    const std::wstring ext = MarkExt(in, &c);
    const bool alpha = c == GUID_ContainerFormatPng || c == GUID_ContainerFormatTiff;
    const UINT w = s.ow(), h = s.oh(), b = MarkBorderPx(w, h, m), ow = w + 2 * b, oh = h + 2 * b;
    if (std::max(ow, oh) > gpu.dc->GetMaximumBitmapSize()) {
        err = L"Imagem grande demais para a placa de vídeo (" + std::to_wstring(ow) + L"×" + std::to_wstring(oh) + L")";
        return false;
    }
    Pixels px;
    if (!RenderSource(gpu, s, w, h, D2D1::RectF(0, 0, float(w), float(h)), !alpha, px, err)) return false;
    auto pf = D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED);
    ComPtr<ID2D1Bitmap1> image, out;
    HRESULT hr;
    const D2D1_RECT_F img = D2D1::RectF(float(b), float(b), float(b + w), float(b + h));
    ComPtr<ID2D1CommandList> text;
    ComPtr<ID2D1Effect> shadow;
    float fontSize = 0;
    if (FAILED(hr = gpu.dc->CreateBitmap(D2D1::SizeU(w, h), px.data.data(), w * 4, D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE, pf), &image)) ||
        FAILED(hr = gpu.dc->CreateBitmap(D2D1::SizeU(ow, oh), nullptr, 0, D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET, pf), &out)) ||
        FAILED(hr = MarkTextList(gpu.dc.Get(), img, m, text, fontSize))) {
        err = HrText(hr);
        return false;
    }
    gpu.dc->SetTarget(out.Get());
    gpu.dc->BeginDraw();
    gpu.dc->SetTransform(D2D1::Matrix3x2F::Identity());
    gpu.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    DrawMarked(gpu.dc.Get(), image.Get(), img, D2D1::RectF(0, 0, float(ow), float(oh)), m, text.Get(), fontSize, shadow);
    hr = gpu.dc->EndDraw();
    gpu.dc->SetTarget(nullptr);
    if (FAILED(hr)) {
        err = HrText(hr);
        return false;
    }
    Pixels done;
    if (!ReadBack(gpu, out.Get(), done)) {
        err = L"Não deu para ler a imagem da placa de vídeo";
        return false;
    }
    done.dpiX = px.dpiX;
    done.dpiY = px.dpiY;
    const std::wstring outPath = Unique(OutDir(in), StemOf(in) + (m.text.empty() ? L" (borda)" : L" (marca)"), ext);
    if (!EncodeToFile(gpu, done, c, outPath, alpha && done.HasAlpha(), err)) return false;
    Log(L"marca: %ls %ux%u, borda %u px", NameOf(outPath).c_str(), ow, oh, b);
    select.push_back(outPath);
    return true;
}
