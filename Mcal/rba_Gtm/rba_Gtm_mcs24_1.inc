
;----------------------------------------------
; Bit definitions for MCS architecture MCS24-1
;----------------------------------------------

; bit definitions for register STA 
.define EN             0
.define IRQ            1
.define ERR            2
.define MCA            3
.define CY             4
.define Z              5
.define V              6
.define N              7
.define CAT            8
.define CWT            9
.define SAT            10

; bit mask definitions for register STA 
.define EN_MSK          2**EN 
.define IRQ_MSK         2**IRQ
.define ERR_MSK         2**ERR
.define MCA_MSK         2**MCA
.define CY_MSK          2**CY
.define Z_MSK           2**Z
.define V_MSK           2**V
.define N_MSK           2**N
.define CAT_MSK         2**CAT
.define CWT_MSK         2**CWT
.define SAT_MSK         2**SAT

; bit definitions for register ACB
.define ACB0           0
.define ACB1           1
.define ACB2           2
.define ACB3           3
.define ACB4           4

; bit mask definitions for register ACB 
.define ACB0_MSK           2**ACB0
.define ACB1_MSK           2**ACB1
.define ACB2_MSK           2**ACB2
.define ACB3_MSK           2**ACB3
.define ACB4_MSK           2**ACB4

; ARU write addresses 
; ARU_WRADDR newly defined in GTM v3, same as ARU_ACCESS
.define  ARU_WRADDR   0x000
.define  ARU_ACCESS   $000
.define  DPLL_WRADDR0 $17F
.define  DPLL_WRADDR1 $180
.define  DPLL_WRADDR2 $181
.define  DPLL_WRADDR3 $182
.define  DPLL_WRADDR4 $183
.define  DPLL_WRADDR5 $184
.define  DPLL_WRADDR6 $185
.define  DPLL_WRADDR7 $186
.define  DPLL_WRADDR8 $187
.define  DPLL_WRADDR9 $188
.define  DPLL_WRADDR10 $189
.define  DPLL_WRADDR11 $18A
.define  DPLL_WRADDR12 $18B
.define  DPLL_WRADDR13 $18C
.define  DPLL_WRADDR14 $18D
.define  DPLL_WRADDR15 $18E
.define  DPLL_WRADDR16 $18F
.define  DPLL_WRADDR17 $190
.define  DPLL_WRADDR18 $191
.define  DPLL_WRADDR19 $192
.define  DPLL_WRADDR20 $193
.define  DPLL_WRADDR21 $194
.define  DPLL_WRADDR22 $195
.define  DPLL_WRADDR23 $196
.define  DPLL_WRADDR24 $197
.define  DPLL_WRADDR25 $198
.define  DPLL_WRADDR26 $199
.define  DPLL_WRADDR27 $19A
.define  DPLL_WRADDR28 $19B
.define  DPLL_WRADDR29 $19C
.define  DPLL_WRADDR30 $19D
.define  DPLL_WRADDR31 $19E
.define  ARU_EMPTY_ADDR $1FE
.define  ARU_FULL_ADDR $1FF


