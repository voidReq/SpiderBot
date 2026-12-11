create_clock -name CLOCK_50 -period 20.000 [get_ports CLOCK_50]
derive_clock_uncertainty
# The HEX displays and the sensor pin are asynchronous: no timing to meet.
set_false_path -from [get_ports LDR]
set_false_path -to   [get_ports {HEX0[*] HEX1[*] HEX2[*] HEX3[*] HEX4[*] HEX5[*] LDR}]
