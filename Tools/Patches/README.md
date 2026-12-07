# USB HAL 兼容补丁

## 用途

用于解决 `CMS32F103` 与 `STM32F107/STM32F103` 在 USB 驱动之间的兼容问题。
每次使用CubeMX重新生成代码后，兼容补丁会被覆盖，此时可以用该差异文件重新应用补丁。不需要手动移植。
使用`CMS32F103`应用USB时，需要使用**STM32F107RB**生成工程。

## 涉及文件

- Drivers/CMSIS/Device/ST/STM32F1xx/Include/stm32f107xc.h
- Drivers/STM32F1xx_HAL_Driver/Src/st m32f1xx_ll_usb.c

## 应用方法
首次使用cubemx生成文件，还未应用过任何补丁时，执行以下命令，即可应用兼容补丁。
```bash
# 检查补丁是否可以应用
git apply --check Tools/Patches/F103_USB_compat.patch
# 应用补丁
git apply Tools/Patches/F103_USB_compat.patch

```

后续二次生成，需要排除`Drivers/CMSIS/Device/ST/STM32F1xx/Include/stm32f107xc.h`文件：

```bash
# 检查补丁是否可以应用
git apply --exclude=Drivers/CMSIS/Device/ST/STM32F1xx/Include/stm32f107xc.h --check Tools/Patches/F103_USB_compat.patch
# 应用补丁
git apply --exclude=Drivers/CMSIS/Device/ST/STM32F1xx/Include/stm32f107xc.h Tools/Patches/F103_USB_compat.patch

```
## 验证方法
 - Keil 重新编译，无报错和警告。
 - 


## 适用版本
- MCU：CMS32F103
- CubeMX MCU: 使用 STM32F107RB生成代码


# USB Printer Class 移植补丁

## 用途
当前工程是基于 STM32F107RBTx 的 USB CDC Class 使用CubeMX生成的工程代码。
现已完成USB Printer Class的移植，重新生成代码后，USB Printer Class会被覆盖，需要使用该补丁重新应用。

## 涉及文件
 - Middlewares/ST/STM32_USB_Device_Library/Core/Src/usbd_core.c
 - USB_DEVICE/App/usb_device.c
 - USB_DEVICE/App/usbd_desc.c
 - USB_DEVICE/Target/usbd_conf.c

## 应用方法
重新使用CubeMX生成代码后，执行以下命令，即可还原USB Printer Class补丁。
```bash
# 检查补丁是否可以应用
git apply --check Tools/Patches/USB_Printer.patch
# 应用补丁
git apply -- Tools/Patches/USB_Printer.patch
```