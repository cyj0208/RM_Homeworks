# 阶段考核作业
## 上板
### 整体配置
- key_task:处理是哪个按键按下，使用队列去跨文件传递key值，同时在oled_task里面的不同分支中处理各个按键的含义
- oled_task:

   1.构建结构体oledcmd存放page(不同模式下显示的不同画面),cursor(光标位置),TimeCountdown(倒计时时间数),lasttime  

   2.将每个page都分别使用一个函数去进行存放，防止主函数里面写成一坨石山，主函数里面主要进行页面，光标的切换等

   3.各个画面，函数为：
  
      void main_menu(uint8_t cursor);
      void mode1_showtemp(float temp);
      void mode1_showstop(float temp);
      void mode2_menu(uint8_t cursor);
      uint8_t mode2_write(float temp);
      void mode2_read(uint8_t count); // 仅作为调试，成功后几乎直接读取完成
      void mode2_show_savetemp(float recv_temp[]);
      uint8_t mode3_TimeCountdown_uartTransmit(void);

- uart_task:进行串口的发送，相对来说比较独立，使用队列获得数据
- temp_task:读取数据，同时创建结构体data,存放temp,i(mode1下读取温度的次数),count(mode2读取到温度个数),run(是否读取数据，用于判断重启，停止),save_temp[] (存储flash发来的5个数据),can_send(判断是否要发送数据)
- can_task:进行接收和发送数据(本次can犯了个非常大的错误，接收can传来的数据时只用4个字节长的数组接收，导致下板接收到的个数直接溢出255，导致各个数据存入的位置发生了变化，找错找了半天)
 
  1.规定协议：上板发送 0x101:录入数据； 0x102:读取数据

  2.上板滤波为0x102，接收下板传来的数据

  3.使用队列将接收回调中断中的数据来传递

## 下板
### 整体配置
- flash_task:存储和读取的数据
- can_task:发送和接收数据

## 注意
- 上下板数据的传递是一个一个传递，flash中的存储的位置是固定的
- 上下板都有添加led，这是为了调试看上板有无发送数据，下板接收数据
