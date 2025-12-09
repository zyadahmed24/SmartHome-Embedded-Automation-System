################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../ADC.c \
../KEYPAD.c \
../LCD.c \
../SERVO.c \
../lm35_sensor.c \
../main.c \
../timer.c 

OBJS += \
./ADC.o \
./KEYPAD.o \
./LCD.o \
./SERVO.o \
./lm35_sensor.o \
./main.o \
./timer.o 

C_DEPS += \
./ADC.d \
./KEYPAD.d \
./LCD.d \
./SERVO.d \
./lm35_sensor.d \
./main.d \
./timer.d 


# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -g2 -gstabs -O1 -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega16 -DF_CPU=1000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


