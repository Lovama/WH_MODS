////////////////////////////////////////////////////////////////////////////////
// O trabalho das ferramentas que rodam no conversor (--worker), com o palco e o progresso na ilha:
//   strip  "Limpar dados da foto": tira localização (GPS), câmera, datas e comentários. JPG, PNG e WebP
//          sem tocar na imagem (só os blocos de dados saem; a orientação fica); HEIC e TIFF são gravados
//          de novo sem os dados. Sai uma cópia ao lado: "foto (sem dados).jpg".
//   trim   "Cortar vídeo": o trecho escolhido no cartão (g_opt.trimStart/End). MP4/MOV com H.264/HEVC e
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

// Corta sem recodificar: as amostras comprimidas passam do leitor para o gravador. O começo vai para o
// quadro-chave anterior ao início; no fim, entram as amostras até a última que aparece antes do fim (e as
// que ela usa de referência).
bool RemuxRange(const std::wstring& in, const std::wstring& out, LONGLONG start, LONGLONG end, size_t index, size_t total,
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
    reader->SetStreamSelection(vIdx, TRUE);
    if (FAILED(hr = reader->SetCurrentMediaType(vIdx, nullptr, vt.Get())) || FAILED(hr = writer->AddStream(vt.Get(), &wv)) ||
        FAILED(hr = writer->SetInputMediaType(wv, vt.Get(), nullptr)))
        return fail(hr);
    if (aIdx != kNone) {
        reader->SetStreamSelection(aIdx, TRUE);
        if (FAILED(hr = reader->SetCurrentMediaType(aIdx, nullptr, at.Get())) || FAILED(hr = writer->AddStream(at.Get(), &wa2)) ||
            FAILED(hr = writer->SetInputMediaType(wa2, at.Get(), nullptr)))
            return fail(hr);
    }
    if (FAILED(hr = writer->BeginWriting())) return fail(hr);
    {
        PROPVARIANT v;
        PropVariantInit(&v);
        v.vt = VT_I8;
        v.hVal.QuadPart = start;
        reader->SetCurrentPosition(GUID_NULL, v);
    }
    // `base`: quando o quadro-chave aparece; `shift`: quando ele é decodificado (antes, se há quadros B). Tudo
    // anda `shift` para trás: a ordem de decodificação continua crescente (sem dois quadros no instante 0) e o
    // áudio segue junto; o vídeo começa uns milissegundos depois do zero, como nos arquivos de câmera.
    LONGLONG base = -1, shift = 0;
    bool vEnd = false, aEnd = aIdx == kNone, tailMode = false;
    std::vector<std::pair<ComPtr<IMFSample>, LONGLONG>> waitingAudio, tail;
    auto write = [&](DWORD stream, IMFSample* s, LONGLONG ts) {
        s->SetSampleTime(ts - shift);
        UINT64 dts = 0;
        if (SUCCEEDED(s->GetUINT64(MFSampleExtension_DecodeTimestamp, &dts)))
            s->SetUINT64(MFSampleExtension_DecodeTimestamp, UINT64(std::max<LONGLONG>(0, LONGLONG(dts) - shift)));
        return writer->WriteSample(stream, s);
    };
    auto flushTail = [&]() -> HRESULT {
        // Até a última amostra (na ordem de decodificação) que aparece antes do fim.
        size_t last = 0;
        for (size_t i = 0; i < tail.size(); i++)
            if (tail[i].second < end) last = i + 1;
        for (size_t i = 0; i < last; i++)
            if (HRESULT h = write(wv, tail[i].first.Get(), tail[i].second); FAILED(h)) return h;
        tail.clear();
        return S_OK;
    };
    int frames = 0;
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
                base = ts;  // O quadro-chave em que o corte começa de fato.
                UINT64 dts = 0;
                shift = SUCCEEDED(sample->GetUINT64(MFSampleExtension_DecodeTimestamp, &dts))
                            ? std::min(base, LONGLONG(dts)) : base;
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
        if (end > start)
            g.progress = (double(index) + std::clamp(double(ts - start) / double(end - start), 0.0, 1.0)) / double(total);
    }
    if (!frames) return fail(E_FAIL);
    if (FAILED(hr = writer->Finalize())) return fail(hr);
    Log(L"cortar: %d quadros sem recodificar, começa em %.2f s (pedido %.2f s)", frames, base / 1e7, start / 1e7);
    return true;
}

bool TrimVideo(const std::wstring& in, const std::wstring& out, size_t index, size_t total, std::wstring& err) {
    if (g_opt.trimEnd <= g_opt.trimStart) {
        err = L"Trecho vazio";
        return false;
    }
    const std::wstring ext = ExtOf(in);
    if ((ext == L".mp4" || ext == L".m4v" || ext == L".mov") &&
        RemuxRange(in, out, g_opt.trimStart, g_opt.trimEnd, index, total, err))
        return true;
    if (g.cancel) return false;
    Log(L"cortar: recodificando (%ls)", err.empty() ? L"formato" : err.c_str());
    err.clear();
    DeleteFileW(out.c_str());
    Media r = Transcode(in, L"mp4", out, true, index, total, err);
    if (r == Media::Retry && !g.cancel) {
        err.clear();
        r = Transcode(in, L"mp4", out, false, index, total, err);
    }
    return r == Media::Ok;
}
