from scipy import signal
from scipy.io import wavfile
import numpy as np
S=48000
rng=np.random.default_rng(1659)
mix=np.zeros((S*9,2))
def time(s):return np.arange(round(S*s))/S
def put(t,x,gain=1.,pan=0.):
 i=round(S*t);n=min(len(x),len(mix)-i)
 mix[i:i+n]+=gain*x[:n,None]*np.array([np.sqrt(1-pan),np.sqrt(1+pan)])
def filt(x,low,high):return signal.sosfilt(signal.butter(2,[low,high],btype='bandpass',fs=S,output='sos'),x)
def norm(x):return x/(np.max(np.abs(x))+1e-8)
def fade(x,up,down):
 t=np.arange(len(x))/S
 return x*np.minimum(1,t/up)*np.minimum(1,(t[-1]-t)/down)
def drum(start,f,g):
 t=time(1.5)
 phase=2*np.pi*f*(t+.026*(1-np.exp(-t/.029)))
 body=(np.sin(phase)+.48*np.sin(1.52*phase+.1)*np.exp(-3*t)+.23*np.sin(2.08*phase))*np.exp(-4.5*t)
 body+=1.2*filt(rng.normal(size=len(t)),180,4400)*np.exp(-30*t)
 put(start,fade(body,.002,.2),g)
for t,f,g in [(.08,61,.28),(.53,102,.11),(.76,104,.095),(1.18,62,.18),(1.42,117,.115),(1.75,54,.37),(3.44,87,.14),(4.91,110,.17),(5.09,141,.12),(5.25,52,.39),(5.72,96,.1),(6.24,71,.18),(6.74,111,.08),(7.24,53,.27)]:
 drum(t,f,g)
# Retain the original drum arrangement, with a short, warm room decay.
dry=mix[:,0].copy()
for side in [-1,1]:
 t=time(1.22)
 h=filt(rng.normal(size=len(t)),95,4150)*np.exp(-5.3*t)*np.minimum(1,t/.032)
 tail=signal.fftconvolve(dry,h/np.linalg.norm(h))
 put(.034,tail,.119,side)
 for delay,amount in [(.019,.076),(.051,.053),(.094,.027)]:
  put(delay+side*.003, filt(dry,135,3400),amount,side)
mix=np.tanh(1.26*mix)
mix=norm(mix)*.68
mix[-24000:]*=np.linspace(1,0,24000)[:,None]
wavfile.write('drums.wav',S,(mix*32767).astype('int16'))
