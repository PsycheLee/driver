# 样例使用指导

examples目录下提供了一系列Driver接口样例，包括DCMI等，供开发者参考，帮助开发者快速入门，进而掌握Driver关键特性。

## 样例列表

|样例目录|子目录            | 功能介绍 |
|--------|-----------------|--------------------------|
|dcmi|[0_configure_manager](./dcmi/dcmi/0_configure_manager/)|本样例展示了从DCMI初始化到用户配置，IP地址配置等。|
|dcmi|[1_query_npuinfo](./dcmi/dcmi/1_query_npuinfo/)|本样例展示了DCMI查询PCIE信息，Board信息，Flash信息等。|
|dcmi|[2_chip_reset](./dcmi/dcmi/2_chip_reset/)|本样例展示了DCMI复位：通过PCIE标准热复位流程复位昇腾AI处理器，包含带内和带外复位模式。|
|dcmi|[3_mcu_upgrade](./dcmi/dcmi/3_mcu_upgrade/)|本样例展示了DCMI的MCU控制升级。|

## 环境准备

编译运行样例前，需获取固件、驱动及CANN软件包安装，详情步骤请参见《[CANN软件安装指南](https://hiascend.com/document/redirect/CannCommunityInstSoftware)》（选择安装场景后，参见“安装NPU驱动固件”章节）。

若对driver仓src目录下的源码有定制，那么在安装CANN软件之后，还需编译源码并部署到环境上，具体操作请参见driver仓下的[README](../README.md)。

## 编译运行

1.设置环境变量。

```bash
# 安装驱动和npu-smi工具环境指定dcmi库路径
export LD_LIBRARY_PATH=~/usr/local/dcmi/:$LD_LIBRARY_PATH
```

2.下载Driver仓代码并传至安装npu-smi工具软件的环境，切换到样例目录。

```bash
# ${git_clone_path} 是Driver仓代码上传到环境上的路径。
# 此处以0_configure_manager(user)下的0_set_user_config样例为例
# 目录与模块对应关系
# 0_configure_manager -- user
# --1)0_set_user_config 获取用户配置
# --2)1_set_ip_address 获取IP地址和mask地址
# 1_query_npuinfo     -- query
# --1)0_get_pcie_info 获取指定设备PCIe 信息
# --2)1_get_board_info 获取指定设备的board信息
# --3)2_get_flash_info 获取flash信息
# 2_chip_reset        -- reset
# --1)0_internal_reset 复位芯片
# --2)1_external_reset 带外复位（仅支持标准PCIe卡环境）
# 3_mcu_upgrade       -- upgrade
# --1)0_set_mcu_upgrade mcu查询和升级
cd ${git_clone_path}/examples/dcmi/dcmi/
```

3.执行以下命令运行样例。

```bash
# 运行方式为 bash run.sh 对应模块 样例子目录序号
bash run.sh user 0
```