set error non-classified off
set error unknown_code off
set error memory off
set error stack off
set hw simif rom 0x7fff
expr /n vcd0_on=0
expr /n dreg0_on=0
expr /n ta1_on=0
expr /n ta2_on=0
expr /n ta3_on=0   
expr /n ta4_on=0
expr /n ta5_on=0
expr /n ta6_on=0
expr /n ta7_on=0
expr /n ta8_on=0
expr /n ta9_on=0
expr /n ta10_on=0
expr /n ta11_on=0
expr /n ta12_on=0
expr /n tb0_on=0
expr /n tc0_on=0
step 500000000 vclk
state
quit
