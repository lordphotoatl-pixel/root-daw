# fxe.sh from to: trims and levels lines that came from ElevenLabs, nothing else
F='silenceremove=start_periods=1:start_threshold=-50dB,areverse,silenceremove=start_periods=1:start_threshold=-50dB,areverse,highpass=f=70,loudnorm=I=-17:TP=-1.5:LRA=9,aresample=24000,afade=t=in:d=0.01,apad=pad_dur=0.12'
mkdir -p $2; for i in $1/*.wav; do ffmpeg -v error -y -i $i -af "$F" -ac 1 $2/$(basename $i); done
