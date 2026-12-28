# tight.sh from to: Tico's pace. Quiet inside a line is never longer than 0.2 s, and it's said a tenth faster, at the same pitch
mkdir -p $2; for i in $1/*.wav; do ffmpeg -v error -y -i $i -af "silenceremove=stop_periods=-1:stop_duration=0.28:stop_threshold=-45dB:stop_silence=0.2,rubberband=tempo=1.1,apad=pad_dur=0.12" -ar 24000 -ac 1 $2/$(basename $i); done
