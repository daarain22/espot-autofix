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

#ifndef _CDSHDG_GTMLIB_MCSASS
#define _CDSHDG_GTMLIB_MCSASS


/* Macros related to location of MCS memory:
   this leaves space for an 8 channel jump table. */
#define GTM_MCSCODE_START  0x20
/**********************************************************************************************/


/* Bit position and mask macros:
   Goes into cdshdg_gtmlib.h */

/* Different (concurrency) compare modes that can be set up [1st word] */
#define CDSHDG_MCSASS_EVTDTA0_MODE_POS 0
#define CDSHDG_MCSASS_EVTDTA0_MODE_LEN 3
#define CDSHDG_MCSASS_EVTDTA0_MODE_MSK 0x7

/* Defined as GTM ATOM ACB42 field: cf. GTM ATOM SOMC mode manual */
#define CDSHDG_MCSASS_MODE_TI_OR_AG  0x0          /* compare time and angle concurrently; first match wins;
                                                     ATOM - serve first */
#define CDSHDG_MCSASS_MODE_TI        0x2          /* compare time [only use parameter 1st word] */
#define CDSHDG_MCSASS_MODE_AG        0x3          /* compare angle [only use parameter 2nd word] */
#define CDSHDG_MCSASS_MODE_TIDOUBLE  0x4          /* double compare time; CCU0 then CCU1; CCU1 toggles */
#define CDSHDG_MCSASS_MODE_AGDOUBLE  0x5          /* double compare angle; CCU0 then CCU1; CCU1 toggles */
#define CDSHDG_MCSASS_MODE_TI_AND_AG 0x6          /* compare time and angle concurrently; both matches must
                                                     occur to trigger event; ATOM - serve last */
#define CDSHDG_MCSASS_MODE_PMT       0x7          /* compare angle with DPLL "pos. minus time"; */

/* save capture values from SR0/SR1: save/don't save [1/0]  [1nd word] */
#define CDSHDG_MCSASS_EVTDTA1_SAVECAPVAL_POS 1
#define CDSHDG_MCSASS_EVTDTA1_SAVECAPVAL_LEN 1
#define CDSHDG_MCSASS_EVTDTA1_SAVECAPVAL_MSK 0x2
#define CDSHDG_MCSASS_SAVECAPVAL_YES         1
#define CDSHDG_MCSASS_SAVECAPVAL_NO          0

/* perform event: perform event/skip event [1/0]  [1st and 2nd word] */
#define CDSHDG_MCSASS_EVTDTA1_PERFORMEVT_POS 4
#define CDSHDG_MCSASS_EVTDTA1_PERFORMEVT_LEN 1
#define CDSHDG_MCSASS_EVTDTA1_PERFORMEVT_MSK 0x10
#define CDSHDG_MCSASS_PERFORMEVT             1
#define CDSHDG_MCSASS_SKIPEVT                0

/* Interrupt mode: generate/ not generate [1/0] IR at given event in sequence [2nd word] */
#define CDSHDG_MCSASS_EVTDTA1_ENIR_POS       2
#define CDSHDG_MCSASS_EVTDTA1_ENIR_LEN       2
#define CDSHDG_MCSASS_EVTDTA1_ENIR_MSK       0x0c
#define CDSHDG_MCSASS_ENIR_CCU0              1
#define CDSHDG_MCSASS_ENIR_CCU1              2
#define CDSHDG_MCSASS_ENIR_CCU0AND1          3
#define CDSHDG_MCSASS_ENIR_NO                0

/* Parameter update mode: allow/disallow [1/0] parameter update before given event in sequence [2nd word] */
#define CDSHDG_MCSASS_EVTDTA1_ENUPD_POS     0
#define CDSHDG_MCSASS_EVTDTA1_ENUPD_LEN     1
#define CDSHDG_MCSASS_EVTDTA1_ENUPD_MSK     0x1
#define CDSHDG_MCSASS_ENUPD_YES             1
#define CDSHDG_MCSASS_ENUPD_NO              0

/* GTM ATOM output level [0/1] [1st word] */
#define CDSHDG_MCSASS_EVTDTA0_OUTLVL_POS     4
#define CDSHDG_MCSASS_EVTDTA0_OUTLVL_LEN     1
#define CDSHDG_MCSASS_EVTDTA0_OUTLVL_MSK     0x10
#define CDSHDG_MCSASS_OUTLVL_HIGH            1
#define CDSHDG_MCSASS_OUTLVL_LOW             0

/* Compare absolute or relative mode [1st and 2nd word] */
#define CDSHDG_MCSASS_EVTDTA_CMPABSREL_POS  5
#define CDSHDG_MCSASS_EVTDTA_CMPABSREL_LEN  2
#define CDSHDG_MCSASS_EVTDTA_CMPABSREL_MSK  0x60

#define CDSHDG_MCSASS_CMPABSREL_ABS    0           /* compare absolute: use parameter as compare value */
#define CDSHDG_MCSASS_CMPABSREL_DMY    1           /* dummy: parameter not used */
#define CDSHDG_MCSASS_CMPABSREL_RELTI  2           /* compare relative time: use parameter + capture(SR0) as
                                                      compare value */
#define CDSHDG_MCSASS_CMPABSREL_RELAG  3           /* compare relative angle: use parameter + capture(SR1) as
                                                      compare value */

/* "Repeat event" marker: 1 - repeat the last N events; 0 don't repeat [1st word] */
#define CDSHDG_MCSASS_RPTEVT_POS  7
#define CDSHDG_MCSASS_RPTEVT_LEN  1
#define CDSHDG_MCSASS_RPTEVT_MSK  0x80
#define CDSHDG_MCSASS_RPTEVT_YES  1
#define CDSHDG_MCSASS_RPTEVT_NO   0

/* pulse end identification flag: pulse end/continue [0/1] [2nd word] */
#define CDSHDG_MCSASS_EVTDTA1_PLSEND_POS  7
#define CDSHDG_MCSASS_EVTDTA1_PLSEND_LEN  1
#define CDSHDG_MCSASS_EVTDTA1_PLSEND_MSK  0x80
#define CDSHDG_MCSASS_PLSEND_YES          0
#define CDSHDG_MCSASS_PLSEND_NO           1

#endif
/* _CDSHDG_GTMLIB_MCSASS */
