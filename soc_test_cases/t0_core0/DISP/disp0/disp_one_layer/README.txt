1. description
   disp 双层驱动 RGB 屏显示图片
2. the configuretion for test
   （1）LCD_LAYER1_INPUT_FRAME_SLT 选择第1层不同输出格式的图片
   （2）LCD_LAYER2_PIXFORMAT 选择第2层的的格式，作为字幕层显示
   （3）外接屏幕的分辨率为 4.3 inch(480*272)
   （4）使用 ilm 或 sram 模式编译运行
3. result
   正常显示滚动字幕
