# score.py <pasta do burst> <de ms> <até ms> [x0,y0,x1,y1]: luminância média por foto.
import sys,os
from PIL import Image
d=sys.argv[1]; lo=int(sys.argv[2]); hi=int(sys.argv[3])
box=tuple(int(x) for x in sys.argv[4].split(',')) if len(sys.argv)>4 else (420,60,640,140)
items=sorted((int(f.split('_')[1][:-4]),f) for f in os.listdir(d))
prev=None
for t,f in items:
    if not (lo<=t<=hi): continue
    im=Image.open(os.path.join(d,f)).convert('L').crop(box)
    v=sum(im.get_flattened_data())/(im.width*im.height)
    print(t, round(v,1))
