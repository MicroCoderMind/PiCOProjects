add_executable(${NAME}
	main.c
        initialization.c
        transfer.c
        interrupts.c
        motion.c
        ledFunctionality.c
        motorControls.c
        sensors.c
        )

# Pull in our pico_stdlib which pulls in commonly used features
target_link_libraries(${NAME} pico_stdlib hardware_gpio hardware_pwm hardware_uart hardware_irq)

# create map/bin/hex file etc.
pico_add_extra_outputs(${NAME})

