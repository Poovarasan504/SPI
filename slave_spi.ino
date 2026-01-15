  volatile char *dir_d=0x2A;
  volatile char *out_d=0x2B;
  volatile char *in_d=0x29;
  volatile char *dir_b=0x24;
  volatile char *out_b=0x25;
  volatile long j=0,i;
  char x,data=0,data1=0x55,CLK;
  void init(void);
  void input_D(void);
  void delay1(int n);
void setup() {
  // put your setup code here, to run once:
 init();
 input_D();
}
  
void init(void){
  *dir_d=0x04;
  *dir_b=0xff;
}
void input_D(void){
   while(1){
   x=*in_d;
   if(x==0x08){
   delay1(15);
   for(j=0;j<8;j++){
       x=*in_d;
       CLK=x&0x01;
       if((x&0x02)&&(CLK==0X01)){
       *out_b=(data|=(1<<j));
       *out_d=((data1>>j)&0x01)<<2;}
       
       else {
        *out_b=(data&= ~(1<<j));
        *out_d=((data1>>j)&0x01)<<2;}
       
        delay1(20);
       
    }  
   }
   *out_b=0;

      }
}
void delay1(int n){
  for(i=0;i<1000*n;i++);
}




void loop() {
  // put your main code here, to run repeatedly:

}
