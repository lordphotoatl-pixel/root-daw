import subprocess,os,re,base64,json,wave,sys
who,folder,out,name=sys.argv[1:5]; RATE=int(os.environ.get('RATE',24000)); KBIT=os.environ.get('KBIT','56k'); block=re.search(r'export const '+who+r' = \{\n(.*?)\n\};',open('lines.mjs').read(),re.S).group(1); order=re.findall(r"^  (\w+): '",block,re.M); spots={}; pcm=b''; t=0
for n in order:
    a=subprocess.run(['ffmpeg','-v','error','-i',f'{folder}/{n}.wav','-f','s16le','-ar',str(RATE),'-ac','1','-'],capture_output=True).stdout
    if len(a)%2: a=a[:-1]
    secs=len(a)/2/RATE; spots[n]=[round(t,3),round(secs,3)]; gap=b'\0\0'*int(RATE*0.25); pcm+=a+gap; t=len(pcm)/2/RATE
open('all.raw','wb').write(pcm)
subprocess.run(['ffmpeg','-v','error','-y','-f','s16le','-ar',str(RATE),'-ac','1','-i','all.raw','-c:a','libmp3lame','-b:a',KBIT,'-id3v2_version','0','-write_xing','1','tico.mp3'],check=True)
cues=json.load(open(sys.argv[6])) if len(sys.argv)>6 else {}
b=open('tico.mp3','rb').read(); print(len(order),t,len(b))
open(out,'w').write("// "+name+"'s voice, made from the words in lines.js with "+(sys.argv[5] if len(sys.argv)>5 else "Kokoro-82M (Apache-2.0, by hexgrad), a computer voice that is nobody's in particular")+", then worked on with ffmpeg. Made again with tools/street-voice.md.\n"
 +"/** Where each line starts, and how long it is, in seconds. */\nexport const SPOTS = "+json.dumps(spots).replace('"','')+";\n/** For each line: when each of its words starts, and when the lips meet for an m, a b or a p, in seconds. */\nexport const CUES = "+json.dumps({n:cues[n] for n in order if n in cues},separators=(',',':')).replace('"','')+";\nexport const VOICE = '"+base64.b64encode(b).decode()+"';\n")
