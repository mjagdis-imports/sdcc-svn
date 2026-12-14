# Configure for SDCC target
set output "whetstone-z80-size.svg"
datafile = "whetstone-z80-sizetable"

# Configure arrow length (to make the plot look nice)
arrowlength = 500

set arrow from 9256, 17744+arrowlength to 9256, 17744
set label "3.5.0" at 9256, 17744+arrowlength
set arrow from 9618, 17521+arrowlength to 9618, 17521
set label "3.6.0" at 9618, 17521+arrowlength
set arrow from 10582, 17210+arrowlength to 10582, 17210
set label "3.8.0" at 10582, 17210+arrowlength
set arrow from 11214, 17472+arrowlength to 11214, 17472
set label "3.9.0" at 11214, 17472+arrowlength
set arrow from 11533, 17144+arrowlength to 11533, 17144
set label "4.0.0" at 11533, 17144+arrowlength
set arrow from 12085, 16505+arrowlength to 12085, 16505
set label "4.1.0" at 12085, 16505+arrowlength
set arrow from 13131, 14541+arrowlength to 13131, 14541
set label "4.2.0" at 13131, 14541+arrowlength
set arrow from 14208, 14632+arrowlength to 14208, 14632
set label "4.3.0" at 14208, 14632+arrowlength
set arrow from 14648, 13602+arrowlength to 14648, 13602
set label "4.4.0" at 14648, 13602+arrowlength
set arrow from 15246, 13344+arrowlength to 15246, 13344
set label "4.5.0" at 15246, 13344+arrowlength
set arrow from 16640, 13165+arrowlength to 16640, 13165
set label "4.6.0" at 16640, 13165+arrowlength

