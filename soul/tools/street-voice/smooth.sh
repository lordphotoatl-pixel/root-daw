# smooth.sh: Tico's finish. Fuller low end, less of the telephone middle and the hard edge, S sounds softened, gently evened out
C='acompressor=threshold=0.13:ratio=2.2:attack=12:release=160:knee=6:makeup=1.9'
A="highpass=f=55:p=1,equalizer=f=200:t=o:w=1.5:g=3.2,equalizer=f=740:t=o:w=0.9:g=-2.2,equalizer=f=1450:t=o:w=0.9:g=-2.6,equalizer=f=3500:t=o:w=1.3:g=-5.5,deesser=i=0.35:m=0.5:f=0.45,$C"
B="highpass=f=50:p=1,equalizer=f=170:t=o:w=1.7:g=4.8,equalizer=f=740:t=o:w=1:g=-3,equalizer=f=1500:t=o:w=1:g=-3.6,equalizer=f=3500:t=o:w=1.5:g=-7.5,treble=f=6500:g=-3,deesser=i=0.45:m=0.5:f=0.45,$C"
EQ="${!1}" python3 smooth.py $2
