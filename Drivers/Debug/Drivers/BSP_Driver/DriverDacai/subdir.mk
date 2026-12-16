################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/BSP_Driver/DriverDacai/Screen.c \
../Drivers/BSP_Driver/DriverDacai/cmd_queue.c \
../Drivers/BSP_Driver/DriverDacai/hmi_driver.c 

OBJS += \
./Drivers/BSP_Driver/DriverDacai/Screen.o \
./Drivers/BSP_Driver/DriverDacai/cmd_queue.o \
./Drivers/BSP_Driver/DriverDacai/hmi_driver.o 

C_DEPS += \
./Drivers/BSP_Driver/DriverDacai/Screen.d \
./Drivers/BSP_Driver/DriverDacai/cmd_queue.d \
./Drivers/BSP_Driver/DriverDacai/hmi_driver.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/BSP_Driver/DriverDacai/%.o Drivers/BSP_Driver/DriverDacai/%.su Drivers/BSP_Driver/DriverDacai/%.cyclo: ../Drivers/BSP_Driver/DriverDacai/%.c Drivers/BSP_Driver/DriverDacai/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xE -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/APP/Screen" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/BSP_Driver/DriverDacai" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/BSP_Driver" -I"E:/CubeIDE/MyObject/QiTIReLiXue/TS009/Drivers/APP" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-BSP_Driver-2f-DriverDacai

clean-Drivers-2f-BSP_Driver-2f-DriverDacai:
	-$(RM) ./Drivers/BSP_Driver/DriverDacai/Screen.cyclo ./Drivers/BSP_Driver/DriverDacai/Screen.d ./Drivers/BSP_Driver/DriverDacai/Screen.o ./Drivers/BSP_Driver/DriverDacai/Screen.su ./Drivers/BSP_Driver/DriverDacai/cmd_queue.cyclo ./Drivers/BSP_Driver/DriverDacai/cmd_queue.d ./Drivers/BSP_Driver/DriverDacai/cmd_queue.o ./Drivers/BSP_Driver/DriverDacai/cmd_queue.su ./Drivers/BSP_Driver/DriverDacai/hmi_driver.cyclo ./Drivers/BSP_Driver/DriverDacai/hmi_driver.d ./Drivers/BSP_Driver/DriverDacai/hmi_driver.o ./Drivers/BSP_Driver/DriverDacai/hmi_driver.su

.PHONY: clean-Drivers-2f-BSP_Driver-2f-DriverDacai

