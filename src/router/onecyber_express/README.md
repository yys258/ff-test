# OneCyber Express SDK
OneCyber 5G快线SDK，采用C语言编程，通过CMakeLists.txt和Makefile进行配置，可通过cmake或直接make进行编译。


# 文件说明
| 目录            | 说明                                       |
| ---------------| ------------------------------------------ |
| onecyber       | onecyber平台相关连接函数                      |
| data_collect   | 设备端数据采集函数                            |
| build          | cmake编译目录                               |
| bin            | 编译目标文件                                 |


# 移植说明
## 1、根据需要修改平台接口文件
### 修改物模型相关文件
根据需要，修改onecyber\onecyber\thing_model目录下的tm_user.c和tm_user.h两个文件，添加或修改物模型对应的函数。
注意这两个文件中定义的读写回调函数名需与物模型中定义的键值名称一致。
### 修改数据采集相关文件
根据需要，修改data_collection目录下的data_coll_api.c文件，实现物模型所要求的数据采集函数接口。
### 修改接口文件
参考SDK根目录下的onecyber_express_intf.sh，根据具体设备实现系统接口，输出到stdout，供onecyber_express程序调用。

## 2、修改SDK根目录下的CMakeLists.txt 或 Makefile
在该文件中指定交叉编译链CMAKE_C_COMPILER或CC，并根据需要设置其余编译选项。

## 3、编译
### cmake方式
进入build目录，首先执行cmake ../，生成Makefile文件；再执行make，生成SDK主程序onecyber_express（默认）；
最后执行make install，在bin目录下获得主程序onecyber_express和接口程序onecyber_dms_intf
### make方式
也可直接在SDK根目录下执行make 和make install，在bin目录下得到主程序onecyber_express和接口程序onecyber_dms_intf

# 注意事项
本SDK已自带ssl库，请确保移植后的系统中带有标准C库（包括libpthread、libm、libdl等），多数Linux系统上具有这些库文件，
但在部分系统（例如OpenWRT）上则需要手动拷贝相应库文件到终端设备上。
