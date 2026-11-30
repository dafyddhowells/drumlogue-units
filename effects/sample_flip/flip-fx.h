#pragma once
#include <cmath>
#include <algorithm>
struct FlipFxSettings { int filter=0, cutoff=8000, resonance=0, sweep=0, rate=100, ringMix=0, ringHz=120, chorusMix=0, chorusDepth=35; };
class FlipFx {
 public:
  void Reset() {
    phase_=ringPhase_=0; position_=count_=0;
    for (int ch=0;ch<2;++ch) { z1_[ch]=z2_[ch]=0; for (int i=0;i<2048;++i) delays_[ch][i]=0; }
    b0_=1;b1_=b2_=a1_=a2_=0;
  }
  void Frame(double left, double right, const FlipFxSettings &s, double *out) {
    const double pi=3.141592653589793;
    double motion=std::sin(phase_*2*pi);
    if (s.filter && count_%64==0) {
      double hz=std::max(40.0,std::min(16000.0,s.cutoff*std::pow(2.0,motion*s.sweep/100*3)));
      double w=2*pi*hz/48000,c=std::cos(w),alpha=std::sin(w)/(2*(0.707+s.resonance/100.0*7.293)),denominator=1+alpha;
      if (s.filter==1) { b0_=(1-c)/2/denominator;b1_=(1-c)/denominator;b2_=b0_; }
      else if (s.filter==2) { b0_=(1+c)/2/denominator;b1_=-(1+c)/denominator;b2_=b0_; }
      else { b0_=alpha/denominator;b1_=0;b2_=-b0_; }
      a1_=-2*c/denominator;a2_=(1-alpha)/denominator;
    }
    for (int ch=0;ch<2;++ch) {
      double x=ch==0?left:right;
      if(s.filter) {
        double y=b0_*x+z1_[ch];z1_[ch]=b1_*x-a1_*y+z2_[ch];z2_[ch]=b2_*x-a2_*y;x=y;
      }
      x*=1-s.ringMix/100.0+s.ringMix/100.0*std::sin(ringPhase_*2*pi);
      delays_[ch][position_]=x;
      if(s.chorusMix) {
        double offset=720+s.chorusDepth/100.0*384*std::sin(phase_*2*pi+ch*pi/2);
        double read=std::fmod(position_-offset+2048,2048), fraction=read-std::floor(read);
        int i=static_cast<int>(std::floor(read));double a=delays_[ch][i],b=delays_[ch][(i+1)%2048];
        x=x*(1-s.chorusMix/200.0)+(a+(b-a)*fraction)*s.chorusMix/200.0;
      }
      out[ch]=std::isfinite(x)?std::max(-1.0,std::min(1.0,x)):0;
    }
    phase_=std::fmod(phase_+s.rate/100.0/48000,1);ringPhase_=std::fmod(ringPhase_+s.ringHz/48000.0,1);
    position_=(position_+1)%2048;++count_;
  }
 private:
  double phase_=0,ringPhase_=0,z1_[2]={},z2_[2]={},delays_[2][2048]={};
  double b0_=1,b1_=0,b2_=0,a1_=0,a2_=0;
  unsigned position_=0,count_=0;
};
