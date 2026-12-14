# Configure for SDCC target
set output "whetstone-mcs51-score.svg"
datafile = "whetstone-mcs51-scoretable"

set title "Whetstone on C8051 V2.1 board (C8051 at 98 MHz)"
show title

# Configure arrow length (to make the plot look nice)
arrowlength = 10

set arrow from 9618, 955.109+arrowlength to 9618, 955.109
set label "3.6.0" at 9618, 955.109+arrowlength
set arrow from 10233, 962.463+arrowlength to 10233, 962.463
set label "3.7.0" at 10233, 962.463+arrowlength
set arrow from 10582, 959.692+arrowlength to 10582, 959.692
set label "3.8.0" at 10582, 959.692+arrowlength
set arrow from 11214, 966.183+arrowlength to 11214, 966.183
set label "3.9.0" at 11214, 966.183+arrowlength
set arrow from 11533, 960.614+arrowlength to 11533, 960.614
set label "4.0.0" at 11533, 960.614+arrowlength
set arrow from 12085, 967.117+arrowlength to 12085, 967.117
set label "4.1.0" at 12085, 967.117+arrowlength
set arrow from 13131, 966.183+arrowlength to 13131, 966.183
set label "4.2.0" at 13131, 966.183+arrowlength
set arrow from 14208, 959.692+arrowlength to 14208, 959.692
set label "4.3.0" at 14208, 959.692+arrowlength
set arrow from 14648, 981.354+arrowlength to 14648, 981.354
set label "4.4.0" at 14648, 981.354+arrowlength
set arrow from 15246, 962.463+arrowlength to 15246, 962.463
set label "4.5.0" at 15246, 962.463+arrowlength
set arrow from 16640, 967.117+arrowlength to 16640, 967.117
set label "4.6.0" at 16640, 967.117+arrowlength

