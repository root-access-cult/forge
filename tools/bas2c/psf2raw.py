#!/usr/bin/env python3
"""PSF1/PSF2 (.gz o nudo) -> BFNT: 256 glifi, header 'BFNT' w h bpr 0."""
import sys, gzip, struct, os, argparse

def parse(path):
    data = gzip.open(path,'rb').read() if path.endswith('.gz') else open(path,'rb').read()
    if data[:2] == b'\x36\x04':                      # PSF1
        mode, charsize = data[2], data[3]
        w, h = 8, charsize
        n = 512 if (mode & 0x01) else 256
        off = 4
    elif data[:4] == b'\x72\xb5\x4a\x86':            # PSF2
        ver,hs,flags,length,charsize,height,width = struct.unpack('<7I', data[4:32])
        w,h,n,off = width,height,length,hs
    else:
        raise ValueError('non e\' PSF')
    bpr = (w+7)//8
    if charsize < bpr*h: raise ValueError('charsize incoerente')
    g=[]
    for i in range(min(n,256)):
        s=off+i*charsize
        g.append(data[s:s+bpr*h].ljust(bpr*h, b'\0'))
    while len(g)<256: g.append(b'\0'*(bpr*h))
    return w,h,bpr,g

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('files',nargs='+')
    ap.add_argument('--outdir',default='gen/fonts')
    a=ap.parse_args()
    os.makedirs(a.outdir,exist_ok=True)
    ok=bad=0
    for f in a.files:
        try:
            w,h,bpr,g=parse(f)
            name=os.path.basename(f)
            for suf in ('.psf.gz','.psf'):
                if name.endswith(suf): name=name[:-len(suf)]
            out=os.path.join(a.outdir,name+'.bfnt')
            with open(out,'wb') as fh:
                fh.write(b'BFNT'+bytes([w,h,bpr,0]))
                for x in g: fh.write(x)
            ok+=1
        except Exception as e:
            print(f"skip {os.path.basename(f)}: {e}",file=sys.stderr); bad+=1
    print(f"convertiti {ok}, scartati {bad} -> {a.outdir}")

if __name__=='__main__': main()
