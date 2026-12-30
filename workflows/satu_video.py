"""python satu_video.py BAGIAN JUMLAH LEBAR"""
import json, math, random, subprocess, sys, threading
from PIL import Image, ImageDraw, ImageFont
FPS = 24
part, total, W = map(int, sys.argv[1:4]); H = W*16//9; S = W/360
tl = json.load(open('build/timeline.json', encoding='utf-8'))
mulai, urut, prev, n = [], [], None, 0
for r in tl:            # waktu awal adegan (agar langkah berlanjut) dan urutan shot
    if r['sc'] != prev: awal, n, prev = r['start'], 0, r['sc']
    mulai.append(awal); urut.append(n); n += 1
fr = [(i,k) for i,r in enumerate(tl) for k in range(r['frames'])]
chunk = fr[len(fr)*part//total : len(fr)*(part+1)//total]
def F(n): return ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', int(n*S))
FT, FJ, FK = F(20), F(26), F(14)
proc = subprocess.Popen(['./satu_render', str(W), str(H)], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
def feed():
    for i,k in chunk:
        r = tl[i]; t = k/FPS
        proc.stdin.write(f"{r['sc']} {r['start']+t:.4f} {k/r['frames']:.4f} {r['start']+t-mulai[i]:.4f} {urut[i]%4} {urut[i]%3}\n".encode())
        proc.stdin.flush()
    proc.stdin.close()
threading.Thread(target=feed, daemon=True).start()
enc = subprocess.Popen(f'ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgb24 -s {W}x{H} -r {FPS} -i - -c:v libx264 -preset medium -crf 20 -pix_fmt yuv420p bagian_{part:02d}.mp4'.split(), stdin=subprocess.PIPE)
def bungkus(d, teks, f):
    baris = ['']
    for w in teks.split():
        c = (baris[-1]+' '+w).strip()
        if d.textlength(c, font=f) > W*.86 and baris[-1]: baris.append(w)
        else: baris[-1] = c
    return baris
for i,k in chunk:
    raw = proc.stdout.read(W*H*3)
    if len(raw) != W*H*3: raise SystemExit('renderer berhenti')
    r = tl[i]; t = k/FPS; dur = r['frames']/FPS; g = r['start']+t
    im = Image.frombytes('RGB', (W,H), raw); d = ImageDraw.Draw(im, 'RGBA')
    if r['sc'] in (0,1):   # hujan
        rnd = random.Random(int(g*FPS)*97)
        for _ in range(90):
            x = rnd.random()*W; y = rnd.random()*H
            d.line([x,y,x-3*S,y+rnd.uniform(10,24)*S], fill=(170,200,240,rnd.randint(35,90)), width=max(1,int(S)))
    if r['sc'] == 2:       # gelembung
        for n in range(20):
            rn = random.Random(n); x = rn.random()*W+math.sin(g*2+n)*5*S; y = (rn.random()*H-g*rn.uniform(25,70)*S)%H; s = rn.uniform(1.5,4.5)*S
            d.ellipse([x-s,y-s,x+s,y+s], outline=(200,250,255,130))
    a = int(255*max(0, min(1, (t-.3)*2.5, (dur-t)*2.5)))
    baris = bungkus(d, r['text'], FT)
    for j,b in enumerate(baris):
        d.text((W/2, H*.80+(j-(len(baris)-1)/2)*28*S), b, font=FT, anchor='mm', fill=(255,255,255,a), stroke_width=int(3*S), stroke_fill=(0,0,0,int(a*.75)))
    if r['bab'] and t < 5:
        a = int(255*max(0, min(1, t*1.2, 5-t)))
        d.text((W/2, 48*S), r['bab'], font=FJ, anchor='mm', fill=(255,214,90,a), stroke_width=int(2*S), stroke_fill=(0,0,0,a))
        d.text((W/2, 78*S), 'SATU LANGKAH · Episode 1', font=FK, anchor='mm', fill=(235,240,255,a))
    # peralihan lembut hanya saat ganti tempat
    pinggir = 1
    if i == 0 or tl[i-1]['sc'] != r['sc']: pinggir = min(pinggir, t*2)
    if i == len(tl)-1 or tl[i+1]['sc'] != r['sc']: pinggir = min(pinggir, (dur-t)*2)
    if pinggir < 1: d.rectangle([0,0,W,H], fill=(0,0,0,int(255*(1-max(0,pinggir)))))
    enc.stdin.write(im.tobytes())
enc.stdin.close(); enc.wait(); proc.wait()
sys.exit(enc.returncode or proc.returncode)
