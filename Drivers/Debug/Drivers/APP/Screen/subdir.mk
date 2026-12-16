################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/APP/Screen/ScreenBtn.c \
../Drivers/APP/Screen/ScreenNotifyText.c \
../Drivers/APP/Screen/ScreenOtherFunc.c 

OBJS += \
./Drivers/APP/Screen/ScreenBtn.o \
./Drivers/APP/Screen/ScreenNotifyText.o \
./Drivers/APP/Screen/ScreenOtherFunc.o 

C_DEPS += \
./Drivers/APP/Screen/ScreenBtn.d \
./Drivers/APP/Screen/ScreenNotifyText.d \
./Drivers/APP/Screen/ScreenOtherFunc.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/APP/Screen/%.o Drivers/APP/Screen/%.su Drivers/APP/Screen/%.cyclo: ../Drivers/APP/Screen/%.c Drivers/APP/Screen/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xE -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/APP/Screen" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/BSP_Driver/DriverDacai" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/BSP_Driver" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/APP" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-APP-2f-Screen

clean-Drivers-2f-APP-2f-Screen:
	-$(RM) ./Drivers/APP/Screen/ScreenBtn.cyclo ./Drivers/APP/Screen/ScreenBtn.d ./Drivers/APP/Screen/ScreenBtn.o ./Drivers/APP/Screen/ScreenBtn.su ./Drivers/APP/Screen/ScreenNotifyText.cyclo ./Drivers/APP/Screen/ScreenNotifyText.d ./Drivers/APP/Screen/ScreenNotifyText.o ./Drivers/APP/Screen/ScreenNotifyText.su ./Drivers/APP/Screen/ScreenOtherFunc.cyclo ./Drivers/APP/Screen/ScreenOtherFunc.d ./Drivers/APP/Screen/ScreenOtherFunc.o ./Drivers/APP/Screen/ScreenOtherFunc.su

.PHONY: clean-Drivers-2f-APP-2f-Screen

