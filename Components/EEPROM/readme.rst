.. _design_components_eeprom:

EEPROM
======

``Components/EEPROM`` 提供 I2C EEPROM 驱动（``eeprom.c``、``eeprom.h``），
默认基于 **24LC32A** （32 Kbit）芯片。在 ``eeprom.h`` 中或通过构建系统定义
唯一一个 ``EEPROM_MODEL_xxx`` 宏即可选择其他 24LCxx 型号，例如
``COMMON_FLAGS += -DEEPROM_MODEL_24LC64``。

支持的型号宏及其派生配置：

.. list-table::
   :header-rows: 1
   :widths: 28 20 20 20 12

   * - 型号宏
     - ``EEPROM_CAPACITY_BYTES``
     - ``EEPROM_ADDR_BYTES``
     - ``EEPROM_PAGE_SIZE``
     - 说明
   * - ``EEPROM_MODEL_24LC01``
     - 128
     - 1
     - 8
     - 1 字节地址
   * - ``EEPROM_MODEL_24LC02``
     - 256
     - 1
     - 8
     - 1 字节地址
   * - ``EEPROM_MODEL_24LC04``
     - 512
     - 1
     - 16
     - 1 字节地址
   * - ``EEPROM_MODEL_24LC08``
     - 1024
     - 1
     - 16
     - 1 字节地址
   * - ``EEPROM_MODEL_24LC16``
     - 2048
     - 1
     - 16
     - 1 字节地址
   * - ``EEPROM_MODEL_24LC64``
     - 8192
     - 2
     - 32
     - 2 字节地址
   * - ``EEPROM_MODEL_24LC128``
     - 16384
     - 2
     - 64
     - 2 字节地址
   * - ``EEPROM_MODEL_24LC256``
     - 32768
     - 2
     - 64
     - 2 字节地址
   * - ``EEPROM_MODEL_24LC512``
     - 65536
     - 2
     - 128
     - 2 字节地址；支持的最大型号
   * - （未定义型号宏）
     - 4096（24LC32A）
     - 2
     - 32
     - 默认配置

单字节地址型号通过从机地址中的块位扩展容量。``EEPROM_BLOCK0_ADDRESS`` 到
``EEPROM_BLOCK7_ADDRESS`` 分别定义为 ``0x50``、``0x52``、...、``0x5E``，
``EEPROM_ADDR`` 默认为 ``EEPROM_BLOCK0_ADDRESS``；访问其他块时请覆盖
``EEPROM_ADDR``。由于 API 使用 ``uint16_t`` 内部地址，支持的最大型号为
24LC512。

所有等待操作都受 ``EEPROM_TIMEOUT_VAL`` 限制（默认取 I2C 驱动中的
``I2C_TIMEOUT_VAL``）。函数返回 ``EEPROM_StateTypedef``：``EEPROM_OK``、
``EEPROM_ERROR`` 或 ``EEPROM_TIMEOUT``。

头文件 API：

* ``EEPROM_StateTypedef eeprom_byte_write_int(I2C_TypeDef *i2cx, uint16_t write_address, uint32_t buffer_size)``
* ``EEPROM_StateTypedef eeprom_byte_read_int(I2C_TypeDef *i2cx, uint16_t read_address, uint32_t buffer_size)``
* ``EEPROM_StateTypedef eeprom_byte_read_dma(I2C_TypeDef *i2cx, uint16_t read_address, uint32_t buffer_size)``
* ``EEPROM_StateTypedef eeprom_byte_write_dma(I2C_TypeDef *i2cx, uint16_t write_address, uint32_t buffer_size)``
* ``EEPROM_StateTypedef eeprom_byte_write(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t write_address)``
* ``EEPROM_StateTypedef eeprom_page_write(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t write_address, uint16_t number_of_byte)``
* ``EEPROM_StateTypedef eeprom_buffer_read(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t read_address, uint16_t number_of_byte)``
* ``EEPROM_StateTypedef eeprom_buffer_write(I2C_TypeDef *i2cx, uint8_t *p_buffer, uint16_t write_address, uint16_t number_of_byte)``
* ``EEPROM_StateTypedef eeprom_wait_standby_state(I2C_TypeDef *i2cx)``

参考测试用例：``soc_test_cases/t0_core0/I2C/i2c0/I2C_eeprom_polling``、
``I2C_eeprom_int`` 和 ``I2C_eeprom_padma`` （均使用
``MIDDLEWARE := EEPROM``）。其他 SoC 配置也存在相同的测试用例。
