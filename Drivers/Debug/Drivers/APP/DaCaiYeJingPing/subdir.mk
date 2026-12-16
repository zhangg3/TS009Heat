################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/APP/DaCaiYeJingPing/cmd_queue.c \
../Drivers/APP/DaCaiYeJingPing/hmi_driver.c 

OBJS += \
./Drivers/APP/DaCaiYeJingPing/cmd_queue.o \
./Drivers/APP/DaCaiYeJingPing/hmi_driver.o 

C_DEPS += \
./Drivers/APP/DaCaiYeJingPing/cmd_queue.d \
./Drivers/APP/DaCaiYeJingPing/hmi_driver.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/APP/DaCaiYeJingPing/%.o Drivers/APP/DaCaiYeJingPing/%.su Drivers/APP/DaCaiYeJingPing/%.cyclo: ../Drivers/APP/DaCaiYeJingPing/%.c Drivers/APP/DaCaiYeJingPing/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xE -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"E:/CubeIDE/test/test2/demo/Drivers/Middleware" -I"E:/CubeIDE/test/test2/demo/Drivers/DaCaiYeJingPing" -I"E:/CubeIDE/test/test2/demo/Drivers/APP/Screen" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-APP-2f-DaCaiYeJingPing

clean-Drivers-2f-APP-2f-DaCaiYeJingPing:
	-$(RM) ./Drivers/APP/DaCaiYeJingPing/cmd_queue.cyclo ./Drivers/APP/DaCaiYeJingPing/cmd_queue.d ./Drivers/APP/DaCaiYeJingPing/cmd_queue.o ./Drivers/APP/DaCaiYeJingPing/cmd_queue.su ./Drivers/APP/DaCaiYeJingPing/hmi_driver.cyclo ./Drivers/APP/DaCaiYeJingPing/hmi_driver.d ./Drivers/APP/DaCaiYeJingPing/hmi_driver.o ./Drivers/APP/DaCaiYeJingPing/hmi_driver.su

.PHONY: clean-Drivers-2f-APP-2f-DaCaiYeJingPing

