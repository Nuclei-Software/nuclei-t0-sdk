.. _design_components_cjson:

CJSON
=====

``Components/CJSON`` 包含单文件 cJSON 库（``cjson.c`` 和 ``cjson.h``，版本
1.7.10）以及 ``build.mk``，后者将该目录添加到 ``C_SRCDIRS`` 和 ``INCDIRS``。

``cjson.h`` 提供的常用 API 包括：

* 解析：``cJSON_Parse``、``cJSON_ParseWithOpts``、``cJSON_GetErrorPtr``。
* 创建：``cJSON_CreateObject``、``cJSON_CreateArray``、
  ``cJSON_CreateString``、``cJSON_CreateNumber``、``cJSON_CreateBool``、
  ``cJSON_CreateNull``、``cJSON_CreateRaw``。
* 访问与修改：``cJSON_GetObjectItem``、
  ``cJSON_GetObjectItemCaseSensitive``、``cJSON_GetArrayItem``、
  ``cJSON_GetArraySize``、``cJSON_AddItemToObject``、``cJSON_AddItemToArray``。
* 输出与释放：``cJSON_Print``、``cJSON_PrintUnformatted``、
  ``cJSON_PrintBuffered``、``cJSON_PrintPreallocated``、``cJSON_Delete``。
* 钩子：``cJSON_InitHooks``。

用法：

.. code-block:: makefile

    MIDDLEWARE := CJSON

.. code-block:: c

    #include "cjson.h"

    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "name", "t0");
    char *text = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
