################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/APP/UpdateUI.c \
../Drivers/APP/blueSendData.c \
../Drivers/APP/calibration.c \
../Drivers/APP/dp_pid.c \
../Drivers/APP/esp32.c \
../Drivers/APP/myCommand.c 

OBJS += \
./Drivers/APP/UpdateUI.o \
./Drivers/APP/blueSendData.o \
./Drivers/APP/calibration.o \
./Drivers/APP/dp_pid.o \
./Drivers/APP/esp32.o \
./Drivers/APP/myCommand.o 

C_DEPS += \
./Drivers/APP/UpdateUI.d \
./Drivers/APP/blueSendData.d \
./Drivers/APP/calibration.d \
./Drivers/APP/dp_pid.d \
./Drivers/APP/esp32.d \
./Drivers/APP/myCommand.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/APP/%.o Drivers/APP/%.su Drivers/APP/%.cyclo: ../Drivers/APP/%.c Drivers/APP/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xE -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/APP/Screen" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/BSP_Driver/DriverDacai" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/BSP_Driver" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/APP" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-APP

clean-Drivers-2f-APP:
	-$(RM) ./Drivers/APP/UpdateUI.cyclo ./Drivers/APP/UpdateUI.d ./Drivers/APP/UpdateUI.o ./Drivers/APP/UpdateUI.su ./Drivers/APP/blueSendData.cyclo ./Drivers/APP/blueSendData.d ./Drivers/APP/blueSendData.o ./Drivers/APP/blueSendData.su ./Drivers/APP/calibration.cyclo ./Drivers/APP/calibration.d ./Drivers/APP/calibration.o ./Drivers/APP/calibration.su ./Drivers/APP/dp_pid.cyclo ./Drivers/APP/dp_pid.d ./Drivers/APP/dp_pid.o ./Drivers/APP/dp_pid.su ./Drivers/APP/esp32.cyclo ./Drivers/APP/esp32.d ./Drivers/APP/esp32.o ./Drivers/APP/esp32.su ./Drivers/APP/myCommand.cyclo ./Drivers/APP/myCommand.d ./Drivers/APP/myCommand.o ./Drivers/APP/myCommand.su

.PHONY: clean-Drivers-2f-APP

