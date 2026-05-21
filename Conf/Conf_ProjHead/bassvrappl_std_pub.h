/*<RBHead>
 ************************************************************************* 
 *                                                                       * 
 *                      ROBERT BOSCH GMBH                                * 
 *                          STUTTGART                                    * 
 *                                                                       * 
 *          Alle Rechte vorbehalten - All rights reserved                * 
 *                                                                       * 
 ************************************************************************* 
																		    
 ************************************************************************* 
 *    Administrative Information (automatically filled in by eASEE)      * 
 ************************************************************************* 
 *	
 * $Filename__:$ 
 * 
 * $Author____:$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User______:$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name______:$ 
 * $Variant___:$ 
 * $Revision__:$ 
 * $Type______:$ 
 * $State_____:$ 
 * $Generated_:$ 
 ************************************************************************* 
 * 
 * $UniqueName:$ 
 * $Component_:$ 
 * 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $History$ 
 * 
 ************************************************************************* 
 </RBHead>*/

#ifndef _BASSVRAPPL_STD_PUB_H
#define _BASSVRAPPL_STD_PUB_H
/*--------------------------------------------------------------------------------------------------
 * Includes
 *--------------------------------------------------------------------------------------------------
 */

 //#include   "bassvrappl_std_dat.h"

 /*--------------------------------------------------------------------------------------------------
 * Defines
 *--------------------------------------------------------------------------------------------------
 */


/* Defines for both coding types: long as well as 23-bit */

#define BASSVRAPPL_CRCTLACC_DIS   0x00   /* CrCtl/ACC deactivated          */
#define BASSVRAPPL_CRCTL          0x01   /* cruise control active          */
#define BASSVRAPPL_ACC            0x02   /* adaptive cruise control active */
#define BASSVRAPPL_ACCF2S         0x03   /* ACC with follow-to-stop active */


/* Defines for 23-bit coding */

#define BASSVRAPPL_SLMPCTL_CODE_LEN   0x2
#define BASSVRAPPL_VEHV_CODE_LEN      0x1
#define BASSVRAPPL_AC_CODE_LEN        0x4
#define BASSVRAPPL_ESP_CODE_LEN       0x1
#define BASSVRAPPL_FAN_CODE_LEN       0x3
#define BASSVRAPPL_ALT_CODE_LEN       0x2
#define BASSVRAPPL_FQTSCD_CODE_LEN    0x1
#define BASSVRAPPL_AIRBG_CODE_LEN     0x1
#define BASSVRAPPL_OTS_CODE_LEN       0x1


#define BASSVRAPPL_NOFUNCCODING    0xFF

#define BASSVRAPPL_FCODINGMAX      0xFF

/* Position of Function  in Message BasSvrAppl_stFCodPresent */

#define BASSVRAPPL_STPOS_SLMPCTL_BP 0x0 /* Position of SLmpCtl in Status message for Function code */
#define BASSVRAPPL_STPOS_AC_BP      0x1 /* Position of AC  in Status message for Function code */
#define BASSVRAPPL_STPOS_ESP_BP     0x2 /* Position of ESP Status message for Function code    */
#define BASSVRAPPL_STPOS_VEHV_BP    0x3 /* Position of VehV Status message for Function code   */
#define BASSVRAPPL_STPOS_FAN_BP     0x4 /* Position of Fan Status message for Function code    */
#define BASSVRAPPL_STPOS_ALT_BP     0x5 /* Position of Alt Status message for Function code    */
#define BASSVRAPPL_STPOS_FQTSCD_BP  0x6 /* Position of FQTSCD status message for Function code */
#define BASSVRAPPL_STPOS_AIRBG1_BP  0x7 /* Position of Airbag status message for Function code */
#define BASSVRAPPL_STPOS_OTS_BP     0x8 /* Position of OTS status message for Function code    */

/* Position of different function in Enable message */

#define BASSVRAPPL_CODE_SLMPCTL_BP 0x0 /* Code Position of SLmpCtl in SLmpCtl Enable Message */
#define BASSVRAPPL_CODE_OTS_BP     0x1 /* Code Position of OTS in SlmpCtl Enable Message     */
#define BASSVRAPPL_CODE_AC_BP      0x0 /* Code Position of AC Type in AC Enable Message      */
#define BASSVRAPPL_AC_MAIN_SWT_BP  0x3 /* Code Position of AC Main switch in AC Enable Msg   */


#define BASSVRAPPL_ACTYP_FRCTRQ_LEN 0x3 /* Code length  of AC Type & TRQ Type sent to AC  */

#define BASSVRAPPL_TRQC_CALC_CAN    0x6 /* Torque Calculation from CAN                    */

#define BASSVRAPPL_SLMPCTL_DISABLE_OTS_HW    0x0 /* SLmpCtl Disabled, OTS via Hardware    */
#define BASSVRAPPL_SLMPCTL_ENABLE_OTS_HW     0x1 /* SLmpCtl Enabled,  OTS via Hardware    */
#define BASSVRAPPL_SLMPCTL_DISABLE_OTS_CAN   0x2 /* SLmpCtl Disabled, OTS via CAN         */
#define BASSVRAPPL_SLMPCTL_ENABLE_OTS_CAN    0x3 /* SLmpCtl Enabled,  OTS via CAN         */

#define BASSVRAPPL_NOAC             0x0      /* No AC                                     */
#define BASSVRAPPL_AC_HW_TRQ_AIRT   0x1      /* AC-> HW , TRQ -> Air Temperature Sensor   */
#define BASSVRAPPL_AC_HW_TRQ_COOLP  0x2      /* AC-> HW  , TRQ -> Cooling fluid pressure  */
#define BASSVRAPPL_AC_CAN_TRQ_AIRT  0x4      /* AC-> CAN , TRQ -> Air Temperature Sensor  */
#define BASSVRAPPL_AC_CAN_TRQ_COOLP 0x5      /* AC-> CAN , TRQ -> Cooling fluid pressure  */
#define BASSVRAPPL_AC_CAN_TRQ_CAN   0x6      /* AC-> CAN , TRQ -> CAN                     */

#define BASSVRAPPL_AC_MAIN_SWT_AVAIL         0x0  /* Main switch information available    */
#define BASSVRAPPL_AC_MAIN_SWT_NOTAVAIL      0x1  /* Main switch information unavailable  */

#define BASSVRAPPL_FAN_VAR1         0x0      /* variant 1 of fan function coding          */
#define BASSVRAPPL_FAN_VAR2         0x1      /* variant 2 of fan function coding          */
#define BASSVRAPPL_FAN_VAR3         0x2      /* variant 3 of fan function coding          */
#define BASSVRAPPL_FAN_VAR4         0x3      /* variant 4 of fan function coding          */
#define BASSVRAPPL_FAN_VAR5         0x4      /* variant 5 of fan function coding          */
#define BASSVRAPPL_FAN_VAR6         0x5      /* variant 6 of fan function coding          */

#define BASSVRAPPL_ALT_VAR1         0x0      /* variant 1 of alternator function coding   */
#define BASSVRAPPL_ALT_VAR2         0x1      /* variant 2 of alternator function coding   */
#define BASSVRAPPL_ALT_VAR3         0x2      /* variant 3 of alternator function coding   */

#define BASSVRAPPL_FQTSCD_DIS       0x0      /* combi sensor deactivated                  */
#define BASSVRAPPL_FQTSCD_ENA       0x1      /* combi sensor activated                    */

#define BASSVRAPPL_AIRBG1_DIS       0x0      /* Airbag deactivated                        */
#define BASSVRAPPL_AIRBG1_ENA       0x1      /* Airbag activated                          */

#define BASSVRAPPL_OTS_DIS          0x0      /* OTS deactivated                           */
#define BASSVRAPPL_OTS_ENA          0x1      /* OTS activated                             */

#define BASSVRAPPL_VEHV_HW          0x0      /* Vehicle velocity via hardware             */
#define BASSVRAPPL_VEHV_CAN         0x1      /* Vehicle velocity via CAN                  */


/* For function coding of ESP no defines are necessary, because translation into internal values here   */
/* operates on system constants and is already performed during function code evaluation                */



/* Defines for long coding */

#define BASSVRAPPL_AUDI    0x01   /* marque: Audi  */
#define BASSVRAPPL_SKODA   0x02   /* marque: Skoda */
#define BASSVRAPPL_SEAT    0x03   /* marque: Seat  */
#define BASSVRAPPL_VW      0x04   /* marque: VW    */

#define BASSVRAPPL_SPMODE1_DIS   0x00   /* special mode 1 disabled */
#define BASSVRAPPL_SPMODE1_ENA   0x01   /* special mode 1 enabled  */

#define BASSVRAPPL_CLASS_SPC    0x00   /* special vehicle class     */
#define BASSVRAPPL_CLASS_CROV   0x01   /* vehicle class: cross-over */
#define BASSVRAPPL_CLASS_A0     0x02   /* vehicle class: A0         */
#define BASSVRAPPL_CLASS_A      0x03   /* vehicle class: A          */
#define BASSVRAPPL_CLASS_B      0x04   /* vehicle class: B          */
#define BASSVRAPPL_CLASS_C      0x05   /* vehicle class: C          */
#define BASSVRAPPL_CLASS_D      0x06   /* vehicle class: D          */

#define BASSVRAPPL_SEDAN     0x00   /* vehicle type: sedan     */
#define BASSVRAPPL_AVANT     0x01   /* vehicle type: avant     */
#define BASSVRAPPL_COUPE     0x02   /* vehicle type: coupe     */
#define BASSVRAPPL_CABRIO    0x03   /* vehicle type: cabriolet */
#define BASSVRAPPL_OFFROAD   0x04   /* vehicle type: off-road  */

#define BASSVRAPPL_IRRELEVANT   0x00   /* market: rest of world (Europe) */
#define BASSVRAPPL_NAMERICA     0x01   /* market: North America          */
#define BASSVRAPPL_CIS_CHINA    0x02   /* market: CIS (GUS) / China      */
#define BASSVRAPPL_SAFRICA      0x04   /* market: South Africa           */
#define BASSVRAPPL_MEXTAIKOR    0x08   /* market: Mexico, Taiwan, Korea  */
#define BASSVRAPPL_BRAZIL       0x10   /* market: Brazil                 */

#define BASSVRAPPL_EU2          0x00   /* exhaustion variant: EU2        */
#define BASSVRAPPL_EU2_BRAZIL   0x01   /* exhaustion variant: EU2_Brazil */
#define BASSVRAPPL_EU3          0x02   /* exhaustion variant: EU3        */
#define BASSVRAPPL_EU4          0x03   /* exhaustion variant: EU4        */
#define BASSVRAPPL_EU4_JAPAN    0x04   /* exhaustion variant: EU4_Japan  */
#define BASSVRAPPL_TLEV1        0x05   /* exhaustion variant: TLEV_1     */
#define BASSVRAPPL_LEV1         0x06   /* exhaustion variant: LEV_1      */
#define BASSVRAPPL_ULEV1        0x07   /* exhaustion variant: ULEV_1     */
#define BASSVRAPPL_SULEV1       0x08   /* exhaustion variant: SULEV_1    */
#define BASSVRAPPL_LEV2         0x09   /* exhaustion variant: LEV_2      */
#define BASSVRAPPL_ULEV2_BIN5   0x0A   /* exhaustion variant: ULEV_2/BIN5   */
#define BASSVRAPPL_SULEV2_BIN2  0x0B   /* exhaustion variant: SULEV_2/BIN2  */
#define BASSVRAPPL_EU5          0x0C   /* exhaustion variant: EU5           */
#define BASSVRAPPL_EU6          0x0D   /* exhaustion variant: EU6           */

#define BASSVRAPPL_STMPRES_NCRIT   0x00   /* not steam-pressure critical */
#define BASSVRAPPL_STMPRES_CRIT    0x01   /* steam-pressure critical     */

#define BASSVRAPPL_PFLT_DIS   0x00   /* no particulate filter */
#define BASSVRAPPL_PFLT_ENA   0x01   /* particulate filter    */

#define BASSVRAPPL_FLQLT_NSPEC     0x00    /* no specific fuel quality              */
#define BASSVRAPPL_FLQLT_LOWOCTANE 0x01    /* fuel quality: low octane              */
#define BASSVRAPPL_FLQLT_ADDITIVE  0x02    /* fuel quality: additive (e.g. ethanol) */
#define BASSVRAPPL_FLQLT_ADDITIVE_2  0x03    /* fuel quality: additive 2, concern coding */

#define BASSVRAPPL_MANUAL      0x00   /* gearbox type: manual                 */
#define BASSVRAPPL_AUTOMATIC   0x01   /* gearbox type: automatic transmission */
#define BASSVRAPPL_CVT         0x02   /* gearbox type: CVT                    */
#define BASSVRAPPL_ASG         0x03   /* gearbox type: ASG                    */
#define BASSVRAPPL_DQ          0x04   /* gearbox type: double clutch          */

#define BASSVRAPPL_VARGEAR   0x00   /* gear-levels: variable */
#define BASSVRAPPL_4GEAR     0x01   /* gear-levels: 4 gears  */
#define BASSVRAPPL_5GEAR     0x02   /* gear-levels: 5 gears  */
#define BASSVRAPPL_6GEAR     0x03   /* gear-levels: 6 gears  */
#define BASSVRAPPL_7GEAR     0x04   /* gear-levels: 7 gears  */
#define BASSVRAPPL_8GEAR     0x05   /* gear-levels: 8 gears  */
#define BASSVRAPPL_9GEAR     0x06   /* gear-levels: 9 gears, concern coding            */
#define BASSVRAPPL_MOREGEAR  0x07   /* gear-levels: more than 9 gears, concern coding  */

#define BASSVRAPPL_PREPOST_DIS   0x00   /* pre-post-setting disabled */
#define BASSVRAPPL_PREPOST_ENA   0x01   /* pre-post-setting enabled  */

#define BASSVRAPPL_ASRESP_DIS   0x00   /* ASR/ESP disabled */
#define BASSVRAPPL_ASRESP_ENA   0x01   /* ASR/ESP enabled  */

#define BASSVRAPPL_CAN_DIS   0x00   /* CAN-bus disabled */
#define BASSVRAPPL_CAN_ENA   0x01   /* CAN-bus enabled  */

#define BASSVRAPPL_AC_DIS   0x00   /* Air-conditioner disabled */
#define BASSVRAPPL_AC_ENA   0x01   /* Air-conditioner enabled  */

#define BASSVRAPPL_FRONT     0x00   /* special feature "Front"   */
#define BASSVRAPPL_QUATTRO   0x01   /* special feature "Quattro" */

#define BASSVRAPPL_HEATER_DIS   0x00   /* heater disabled */
#define BASSVRAPPL_HEATER_ENA   0x01   /* heater enabled  */

#define BASSVRAPPL_ACZONE_1_2   0x00   /* 1/2-zone AC */
#define BASSVRAPPL_ACZONE_4     0x01   /* 4-zone AC   */

#define BASSVRAPPL_SPMODE2_DIS   0x00   /* special mode 2 disabled */
#define BASSVRAPPL_SPMODE2_ENA   0x01   /* special mode 2 enabled  */

#define BASSVRAPPL_NIVEAU_DIS   0x00   /* niveau regulation disabled */
#define BASSVRAPPL_NIVEAU_ENA   0x01   /* niveau regulation enabled  */

#define BASSVRAPPL_TRLCTL_DIS   0x00   /* trailer control disabled */
#define BASSVRAPPL_TRLCTL_ENA   0x01   /* trailer control enabled  */

#define BASSVRAPPL_SGLPUMP_LOWPWR    0x00   /* fuel control: single pump, low power  */
#define BASSVRAPPL_SGLPUMP_HIGHPWR   0x01   /* fuel control: single pump, high power */
#define BASSVRAPPL_DBLPUMP_LOWPWR    0x02   /* fuel control: two pumps, low power    */
#define BASSVRAPPL_DBLPUMP_HIGHPWR   0x03   /* fuel control: two pumps, high power   */

#define BASSVRAPPL_FANACC_DIS   0x00   /* fan-accoustic measures disabled */
#define BASSVRAPPL_FANACC_1     0x01   /* fan-accoustic measure 1 enabled */
#define BASSVRAPPL_FANACC_2     0x02   /* fan-accoustic measure 2 enabled */
#define BASSVRAPPL_FANACC_3     0x04   /* fan-accoustic measure 3 enabled */

#define BASSVRAPPL_FANTYPE_DIS       0x00   /* no fan-control in use                     */
#define BASSVRAPPL_SINGLE_STEP       0x01   /* one stepped fan                           */
#define BASSVRAPPL_DOUBLE_STEP       0x02   /* two stepped fans                          */
#define BASSVRAPPL_SINGLE_CONT       0x03   /* one continuous fan                        */
#define BASSVRAPPL_DOUBLE_CONT       0x04   /* two continuous fans                       */
#define BASSVRAPPL_DOUBLECTL_CONT    0x05   /* two continuous fans with two controllers  */
#define BASSVRAPPL_DBLCONT_SGLSTEP   0x06   /* two continous plus one stepped fan        */

#define BASSVRAPPL_ADDPMP_DIS   0x00   /* electrical AddOn-Pump deactivated    */
#define BASSVRAPPL_ADDPMP_ENA   0x01   /* electrical AddOn-Pump activated      */
#define BASSVRAPPL_ADDPMP_DBL   0x02   /* two electrical AddOn-Pumps activated */
#define BASSVRAPPL_ADDPMP_3     0x03   /* add on pump step 3 activated, concern coding */

#define BASSVRAPPL_DRIVER_LEFT  0x00   /* left-hand driven vehicle  */
#define BASSVRAPPL_DRIVER_RIGHT 0x01   /* right-hand driven vehicle */

#define BASSVRAPPL_SPMODE3_DIS   0x00   /* special mode 3 disabled */
#define BASSVRAPPL_SPMODE3_ENA   0x01   /* special mode 3 enabled  */



/* Defines for concern coding */

#define BASSVRAPPL_COD_MARQUE_DIS      0x00   /* marque unused                                    */
#define BASSVRAPPL_COD_MARQUE_1        0x01   /* marque 1                                         */
#define BASSVRAPPL_COD_MARQUE_2        0x02   /* marque 2                                         */
#define BASSVRAPPL_COD_MARQUE_3        0x03   /* marque 3                                         */
#define BASSVRAPPL_COD_MARQUE_4        0x04   /* marque 4                                         */
#define BASSVRAPPL_COD_MARQUE_5        0x05   /* marque 5                                         */
#define BASSVRAPPL_COD_MARQUE_6        0x06   /* marque 6                                         */
#define BASSVRAPPL_COD_MARQUE_7        0x07   /* marque 7                                         */

#define BASSVRAPPL_COD_VEHTYPE_DIS     0x00   /* vehicle type unused                              */
#define BASSVRAPPL_COD_VEHTYPE_1       0x01   /* vehicle type base variant                        */
#define BASSVRAPPL_COD_VEHTYPE_2       0x02   /* vehicle type 1                                   */
#define BASSVRAPPL_COD_VEHTYPE_3       0x03   /* vehicle type 2                                   */
#define BASSVRAPPL_COD_VEHTYPE_4       0x04   /* vehicle type 3                                   */
#define BASSVRAPPL_COD_VEHTYPE_5       0x05   /* vehicle type 4                                   */
#define BASSVRAPPL_COD_VEHTYPE_6       0x06   /* vehicle type 5                                   */
#define BASSVRAPPL_COD_VEHTYPE_7       0x07   /* vehicle type 6                                   */

#define BASSVRAPPL_COD_MARKET_DIS      0x00   /* market unused                                    */
#define BASSVRAPPL_COD_MARKET_1        0x01   /* country 1                                        */
#define BASSVRAPPL_COD_MARKET_2        0x02   /* country 2                                        */
#define BASSVRAPPL_COD_MARKET_3        0x03   /* country 3                                        */

#define BASSVRAPPL_COD_GBXTYPE_MA      0x01   /* manual transmission                              */
#define BASSVRAPPL_COD_GBXTYPE_AT      0x02   /* automtic transmission                            */
#define BASSVRAPPL_COD_GBXTYPE_CVT     0x03   /* CVT                                              */
#define BASSVRAPPL_COD_GBXTYPE_ASG     0x04   /* ASG                                              */
#define BASSVRAPPL_COD_GBXTYPE_DCL     0x05   /* double clutch transmission                       */
#define BASSVRAPPL_COD_GBXTYPE_FREE_1  0x06   /* free 1                                           */
#define BASSVRAPPL_COD_GBXTYPE_FREE_2  0x07   /* free 2                                           */

#define BASSVRAPPL_COD_GBXSPRD_DIS     0x00   /* gearbox spread unused                            */
#define BASSVRAPPL_COD_GBXSPRD_ENA     0x01   /* gearbox spread special variant                   */

#define BASSVRAPPL_COD_TNKVOL_1        0x00   /* fuel volume 1                                    */
#define BASSVRAPPL_COD_TNKVOL_2        0x01   /* fuel volume 2                                    */

#define BASSVRAPPL_COD_ACCCOMPR_1      0x00   /* air condition compressor size 1                  */
#define BASSVRAPPL_COD_ACCCOMPR_2      0x01   /* air condition compressor size 2                  */

#define BASSVRAPPL_AC_CON_DIS          0x00   /* Air-conditioner disabled                         */
#define BASSVRAPPL_AC_CON_LVL1         0x01   /* Air-conditioner Level 1                          */
#define BASSVRAPPL_AC_CON_LVL2         0x02   /* Air-conditioner Level 2                          */
#define BASSVRAPPL_AC_CON_LVL3         0x03   /* Air-conditioner Level 3                          */

#define BASSVRAPPL_COD_AIRBAG_DIS      0x00   /* airbag not available                             */
#define BASSVRAPPL_COD_AIRBAG_ENA      0x01   /* airbag enabled                                   */

#define BASSVRAPPL_PARK_DIS            0x00   /* parkhilfe disabled, concern and long coding      */
#define BASSVRAPPL_PARK_ENA            0x01   /* parkhilfe enabled,  concern and long coding      */

#define BASSVRAPPL_COD_GEN_DIS         0x00   /* generator disabled                               */
#define BASSVRAPPL_COD_GEN_1           0x01   /* generator type 1                                 */
#define BASSVRAPPL_COD_GEN_2           0x02   /* generator type 2                                 */
#define BASSVRAPPL_COD_GEN_3           0x03   /* generator type 3                                 */

#define BASSVRAPPL_COD_FANACC_DIS      0x00   /* fan acoustic step disabled                       */
#define BASSVRAPPL_COD_FANACC_1        0x01   /* fan acoustic step 1                              */
#define BASSVRAPPL_COD_FANACC_2        0x02   /* fan acoustic step 2                              */
#define BASSVRAPPL_COD_FANACC_3        0x03   /* fan acoustic step 3                              */

#define BASSVRAPPL_COD_BLKHTR_DIS      0x00   /* block heater disabled                            */
#define BASSVRAPPL_COD_BLKHTR_ENA      0x01   /* block heater enabled                             */

#define BASSVRAPPL_QSP_DIS             0x00   /* quattro sport disabled, concern and long coding  */
#define BASSVRAPPL_QSP_ENA             0x01   /* quattro sport enabled, concern and long coding   */

#define BASSVRAPPL_COD_STRTSTP_DIS     0x00   /* start stop system disabled                       */
#define BASSVRAPPL_COD_STRTSTP_ENA     0x01   /* start stop system enabled                        */

#define BASSVRAPPL_COD_SNOWLID_DIS     0x00   /* snow lid disabled                                */
#define BASSVRAPPL_COD_SNOWLID_ENA     0x01   /* snow lid enabled                                 */

#define BASSVRAPPL_COD_HGB1_DIS        0x00   /* voluntary high speed limitation inactive         */
#define BASSVRAPPL_COD_HGB1_ENA        0x01   /* voluntary high speed limitation active           */

#define BASSVRAPPL_COD_HGB2_DIS        0x00   /* legal high speed limitation inactive             */
#define BASSVRAPPL_COD_HGB2_1          0x01   /* legal high speed limitation vmax 1 active        */
#define BASSVRAPPL_COD_HGB2_2          0x02   /* legal high speed limitation vmax 2 active        */
#define BASSVRAPPL_COD_HGB2_3          0x03   /* legal high speed limitation vmax 3 active        */

#define BASSVRAPPL_COD_DKH_DIS         0x00   /* engine speed stabilization inactive              */
#define BASSVRAPPL_COD_DKH_1           0x01   /* engine speed stabilization conf 1 active         */
#define BASSVRAPPL_COD_DKH_2           0x02   /* engine speed stabilization conf 2 active         */
#define BASSVRAPPL_COD_DKH_3           0x03   /* engine speed stabilization conf 3 active         */

#define BASSVRAPPL_COD_EXH_DIS         0x00   /* exhaust 1 or unused                              */
#define BASSVRAPPL_COD_EXH_1           0x01   /* exhaust 2                                        */
#define BASSVRAPPL_COD_EXH_2           0x02   /* exhaust 3                                        */
#define BASSVRAPPL_COD_EXH_3           0x03   /* exhaust 4                                        */
#define BASSVRAPPL_COD_EXH_4           0x04   /* exhaust 5                                        */
#define BASSVRAPPL_COD_EXH_5           0x05   /* exhaust 6                                        */
#define BASSVRAPPL_COD_EXH_6           0x06   /* exhaust 7                                        */
#define BASSVRAPPL_COD_EXH_7           0x07   /* exhaust 8                                        */

#define BASSVRAPPL_COD_WIV_DIS         0x00   /* service interval extension disbled               */
#define BASSVRAPPL_COD_WIV_1           0x01   /* service interval extension configuration 1       */
#define BASSVRAPPL_COD_WIV_2           0x02   /* service interval extension configuration 2       */
#define BASSVRAPPL_COD_WIV_3           0x03   /* service interval extension configuration 3       */

#endif
