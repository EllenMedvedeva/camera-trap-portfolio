################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/W5500_Src/socket.c \
../Src/W5500_Src/w5500.c \
../Src/W5500_Src/wizchip_conf.c 

OBJS += \
./Src/W5500_Src/socket.o \
./Src/W5500_Src/w5500.o \
./Src/W5500_Src/wizchip_conf.o 

C_DEPS += \
./Src/W5500_Src/socket.d \
./Src/W5500_Src/w5500.d \
./Src/W5500_Src/wizchip_conf.d 


# Each subdirectory must supply rules for building sources it contributes
Src/W5500_Src/%.o Src/W5500_Src/%.su Src/W5500_Src/%.cyclo: ../Src/W5500_Src/%.c Src/W5500_Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F429IGTx -c -I../Inc -I"D:/Program Files/STM32CubeIDE_1.15.1/workspace_1.15.1/diplom_v1.3/CMSIS/Include" -I"D:/Program Files/STM32CubeIDE_1.15.1/workspace_1.15.1/diplom_v1.3/CMSIS/Device/ST/STM32F4xx/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src-2f-W5500_Src

clean-Src-2f-W5500_Src:
	-$(RM) ./Src/W5500_Src/socket.cyclo ./Src/W5500_Src/socket.d ./Src/W5500_Src/socket.o ./Src/W5500_Src/socket.su ./Src/W5500_Src/w5500.cyclo ./Src/W5500_Src/w5500.d ./Src/W5500_Src/w5500.o ./Src/W5500_Src/w5500.su ./Src/W5500_Src/wizchip_conf.cyclo ./Src/W5500_Src/wizchip_conf.d ./Src/W5500_Src/wizchip_conf.o ./Src/W5500_Src/wizchip_conf.su

.PHONY: clean-Src-2f-W5500_Src

