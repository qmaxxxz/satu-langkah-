import json, math, os, subprocess
FPS = 24
def run(*a): return subprocess.run(a, check=True, capture_output=True, text=True).stdout
def durasi(f): return float(run('ffprobe','-v','error','-show_entries','format=duration','-of','csv=p=0',f))
rows, sc, bab = [], 0, ''
for s in open('satu_naskah.txt', encoding='utf-8'):
    s = s.strip()
    if not s: continue
    if s[0] == '#': bab = s[1:].strip(); continue
    if s[0] == '@': sc = int(s[1:]); continue
    rows.append(dict(sc=sc, text=s, bab=bab)); bab = ''
narator = os.environ.get('NARATOR', '1') == '1'
batas = float(os.environ.get('BATAS_DETIK') or 0)
os.makedirs('build/a', exist_ok=True)
mesin = None; tl = []; t = 0.0
for i, r in enumerate(rows):
    src = next((f'suara/{i+1:04d}.{e}' for e in ('wav','mp3','m4a') if os.path.exists(f'suara/{i+1:04d}.{e}')), None)
    if not src and narator:
        if mesin is None:
            from supertonic import TTS
            mesin = TTS(auto_download=True)
        src = f'build/a/{i}_t.wav'
        wav, _ = mesin.synthesize(r['text'], voice_style=mesin.get_voice_style(voice_name='M1'), lang='id', speed=0.9)
        mesin.save_audio(wav, src)
    bicara = durasi(src) if src else len(r['text'].split()) / 2.0
    frames = math.ceil(max(8.2, bicara + 2.6) * FPS)
    masuk = ['-i', src] if src else ['-f','lavfi','-i','anullsrc=r=48000:cl=mono']
    run('ffmpeg','-y',*masuk,'-af','aresample=48000,adelay=500,apad','-ac','1','-t',f'{frames/FPS:.6f}',f'build/a/{i}.wav')
    r.update(start=t, frames=frames, bicara=bicara); tl.append(r); t += frames/FPS
    if batas and t >= batas: break
json.dump(tl, open('build/timeline.json','w'), ensure_ascii=False)
open('build/list.txt','w').write(''.join(f"file 'a/{i}.wav'\n" for i in range(len(tl))))
pad = "0.022*(sin(2*PI*220*t)+sin(2*PI*261.63*t)+sin(2*PI*329.63*t))*(0.7+0.3*sin(2*PI*0.11*t))"
run('ffmpeg','-y','-f','concat','-safe','0','-i','build/list.txt','-f','lavfi','-i',f"aevalsrc='{pad}':s=48000:d={t:.3f}",
    '-f','lavfi','-i',f'anoisesrc=c=pink:r=48000:a=0.06:d={t:.3f}','-filter_complex',
    f'[2:a]highpass=f=700,lowpass=f=6000,volume=0.5[h];[1:a]afade=t=in:d=3,afade=t=out:st={max(0,t-4):.2f}:d=4[p];[0:a][p][h]amix=inputs=3:duration=first:normalize=0,alimiter=limit=0.95[a]',
    '-map','[a]','-c:a','aac','-b:a','160k','build/audio.m4a')
print(f'Durasi total: {t/60:.1f} menit, {len(tl)} kalimat')
