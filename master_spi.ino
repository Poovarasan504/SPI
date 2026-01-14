  volatile char *dir_d=0x2A;
  volatile char *in_d=0x29;
  volatile char *dir_b=0x24;
  volatile char *out_b=0x25;
  volatile char *in_b=0x23;
  volatile char *dir_c=0x27;
  volatile char *out_c=0x28;
  volatile long j,i;
  char x,data1=0xAA,data3=0;
void init(void);
void SCK_pulse(void);
void output_B(void);
void output_C(void);
void delay1(int n);
void setup() {
  // put your setup code here, to run once:
  init();
  output_B();
}

void init(){
  *dir_d=0x00;
  *dir_b=0xfb;
  *dir_c=0xff;
}
void SCK_pulse(){
   delay1(10);
   for(j=0;j<8;j++){
     char y=((data1>>j)&0x01)<<1;
     *out_b=y|(1<<0); // sck=1
      delay1(10);
      output_C();
      *out_b=0; //sck=0
       delay1(10);
        
       }
       
}
void output_B(){
  
  while(1){
    x=*in_d;
    while(x==0){
     x=*in_d;
     if(x==0x01){
      *out_b=0x08; //chip select 1 ,SCK =0
       SCK_pulse();
        }
       else if(x==0x02){
       *out_b=0x10; //chip select 1 ,SCK =0
       SCK_pulse();}
       else if(x==0x04){
       *out_b=0x20; //chip select 1 ,SCK =0
        SCK_pulse();}
      
  }
   *out_c=0;

}
}
void delay1(int n){
  for(i=0;i<1000*n;i++);
}
void output_C(){
    x=*in_b;
    if(x&0x04) {
        *out_c=(data3 |=(1<<j));
        }
    else *out_c=data3 &= ~(1<<j);
}

void loop() {
  // put your main code here, to run repeatedly:

}
