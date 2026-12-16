################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/BSP_Driver/delay.c \
../Drivers/BSP_Driver/stmflash.c 

OBJS += \
./Drivers/BSP_Driver/delay.o \
./Drivers/BSP_Driver/stmflash.o 

C_DEPS += \
./Drivers/BSP_Driver/delay.d \
./Drivers/BSP_Driver/stmflash.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/BSP_Driver/%.o Drivers/BSP_Driver/%.su Drivers/BSP_Driver/%.cyclo: ../Drivers/BSP_Driver/%.c Drivers/BSP_Driver/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xE -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/APP/Screen" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/BSP_Driver/DriverDacai" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/BSP_Driver" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/APP" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-BSP_Driver

clean-Drivers-2f-BSP_Driver:
	-$(RM) ./Drivers/BSP_Driver/delay.cyclo ./Drivers/BSP_Driver/delay.d ./Drivers/BSP_Driver/delay.o ./Drivers/BSP_Driver/delay.su ./Drivers/BSP_Driver/stmflash.cyclo ./Drivers/BSP_Driver/stmflash.d ./Drivers/BSP_Driver/stmflash.o ./Drivers/BSP_Driver/stmflash.su

.PHONY: clean-Drivers-2f-BSP_Driver

