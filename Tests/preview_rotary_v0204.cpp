#include "../Source/RotaryViewLayout.h"
#include "../DSP/Rotary.h"
#include <iostream>
int main(){
 srv::RotaryCabinet motor;motor.prepare(48000);srv::RotarySettings s;s.model=2;s.route=srv::RotaryRoute::Parallel;s.speed=srv::MotorMode::Slow;motor.configure(s);
 for(int i=0;i<48000*4;++i)motor.advance();
 for(int f=0;f<240;++f){
  if(f==60){s.speed=srv::MotorMode::Fast;motor.configure(s);}
  if(f==138){s.speed=srv::MotorMode::Stop;motor.configure(s);}
  for(int n=0;n<1600;++n)motor.advance();
  std::cout<<f<<" "<<srvRotaryUi::geminiSourceFrame(motor.hornAngle())<<" "<<srvRotaryUi::geminiSourceFrame(motor.rotorAngle())<<" "<<int(motor.hornHz()*60+.5f)<<" "<<int(motor.rotorHz()*60+.5f)<<" "<<(f<60?"SLOW":f<138?"FAST":"STOP")<<"\n";
 }
}
