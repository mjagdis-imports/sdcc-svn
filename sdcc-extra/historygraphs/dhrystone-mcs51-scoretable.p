# Configure for SDCC target
set output "dhrystone-mcs51-score.svg"
datafile = "dhrystone-mcs51-scoretable"

set title "Dhrystone on C8051 V2.1 board (C8051 at 98 MHz)"
show title

# Configure arrow length (to make the plot look nice)
arrowlength = 25

set arrow from 9618, 6060+arrowlength to 9618, 6060
set label "3.6.0" at 9618, 6060+arrowlength
set arrow from 10233, 6063+arrowlength to 10233, 6063
set label "3.7.0" at 10233, 6063+arrowlength
set arrow from 10582, 5973+arrowlength to 10582, 5973
set label "3.8.0" at 10582, 5973+arrowlength
set arrow from 11214, 5968+arrowlength to 11214, 5968
set label "3.9.0" at 11214, 5968+arrowlength
set arrow from 11533, 5953+arrowlength to 11533, 5953
set label "4.0.0" at 11533, 5953+arrowlength
set arrow from 12085, 5990+arrowlength to 12085, 5990
set label "4.1.0" at 12085, 5990+arrowlength
set arrow from 13131, 5992+arrowlength to 13131, 5992
set label "4.2.0" at 13131, 5992+arrowlength
set arrow from 14208, 6016+arrowlength to 14208, 6016
set label "4.3.0" at 14208, 6016+arrowlength
set arrow from 14648, 6282+arrowlength to 14648, 6282
set label "4.4.0" at 14648, 6282+arrowlength
set arrow from 15246, 6091+arrowlength to 15246, 6091
set label "4.5.0" at 15246, 6091+arrowlength
set arrow from 16640, 6067+arrowlength to 16640, 6067
set label "4.6.0" at 16640, 6067+arrowlength

