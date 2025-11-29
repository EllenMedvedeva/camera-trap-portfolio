################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/button.c \
../Src/cam.c \
../Src/dcmi.c \
../Src/dma2.c \
../Src/fmc.c \
../Src/http.c \
../Src/i2c.c \
../Src/main.c \
../Src/mqtt_cm.c \
../Src/spi4.c \
../Src/syscalls.c \
../Src/sysmem.c \
../Src/tim2.c \
../Src/tim3.c \
../Src/tim4.c \
../Src/w5500_cm.c 

OBJS += \
./Src/button.o \
./Src/cam.o \
./Src/dcmi.o \
./Src/dma2.o \
./Src/fmc.o \
./Src/http.o \
./Src/i2c.o \
./Src/main.o \
./Src/mqtt_cm.o \
./Src/spi4.o \
./Src/syscalls.o \
./Src/sysmem.o \
./Src/tim2.o \
./Src/tim3.o \
./Src/tim4.o \
./Src/w5500_cm.o 

C_DEPS += \
./Src/button.d \
./Src/cam.d \
./Src/dcmi.d \
./Src/dma2.d \
./Src/fmc.d \
./Src/http.d \
./Src/i2c.d \
./Src/main.d \
./Src/mqtt_cm.d \
./Src/spi4.d \
./Src/syscalls.d \
./Src/sysmem.d \
./Src/tim2.d \
./Src/tim3.d \
./Src/tim4.d \
./Src/w5500_cm.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F4 -DSTM32F429IGTx -c -I../Inc -I"D:/Program Files/STM32CubeIDE_1.15.1/workspace_1.15.1/diplom_v1.3/CMSIS/Include" -I"D:/Program Files/STM32CubeIDE_1.15.1/workspace_1.15.1/diplom_v1.3/CMSIS/Device/ST/STM32F4xx/Include" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/button.cyclo ./Src/button.d ./Src/button.o ./Src/button.su ./Src/cam.cyclo ./Src/cam.d ./Src/cam.o ./Src/cam.su ./Src/dcmi.cyclo ./Src/dcmi.d ./Src/dcmi.o ./Src/dcmi.su ./Src/dma2.cyclo ./Src/dma2.d ./Src/dma2.o ./Src/dma2.su ./Src/fmc.cyclo ./Src/fmc.d ./Src/fmc.o ./Src/fmc.su ./Src/http.cyclo ./Src/http.d ./Src/http.o ./Src/http.su ./Src/i2c.cyclo ./Src/i2c.d ./Src/i2c.o ./Src/i2c.su ./Src/main.cyclo ./Src/main.d ./Src/main.o ./Src/main.su ./Src/mqtt_cm.cyclo ./Src/mqtt_cm.d ./Src/mqtt_cm.o ./Src/mqtt_cm.su ./Src/spi4.cyclo ./Src/spi4.d ./Src/spi4.o ./Src/spi4.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su ./Src/tim2.cyclo ./Src/tim2.d ./Src/tim2.o ./Src/tim2.su ./Src/tim3.cyclo ./Src/tim3.d ./Src/tim3.o ./Src/tim3.su ./Src/tim4.cyclo ./Src/tim4.d ./Src/tim4.o ./Src/tim4.su ./Src/w5500_cm.cyclo ./Src/w5500_cm.d ./Src/w5500_cm.o ./Src/w5500_cm.su

.PHONY: clean-Src

