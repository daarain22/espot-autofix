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

#ifndef KNDET_MEASWINCTL_H_
#define KNDET_MEASWINCTL_H_

#include "common.h"
#include "cdshdg_gtmlib_prot.h"
#include "cdshdg_gtmlib.h"

/* ++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++ definition of general sequencer settings +++ */
/* ++++++++++++++++++++++++++++++++++++++++++++++++ */

/* number of max. used sequence elements */
#define KNDET_MEASWINCTL_SEQLEN                         4

/* typedefs */

/* Type for event sequence element */
typedef struct
{
    uint32 evn;
    uint32 odd;
} KnDet_MeasWinCtl_Event_t;

/* Type for sequence */
typedef struct
{
    KnDet_MeasWinCtl_Event_t seq[KNDET_MEASWINCTL_SEQLEN];
} KnDet_MeasWinCtl_Sequence_t;

/* Type for capture values */
typedef struct
{
    uint32 time;
    uint32 angle;
} KnDet_MeasWinCtl_TStmps_t;

/* Type for window configuration */
typedef struct
{
    CDShdg_GTMLib_ChlMCSRam_t *ChlMCSRam_p;     // ptr to channel work data in MCSRam
    KnDet_MeasWinCtl_Sequence_t *Seq_p;         // ptr to sequence array in MCSRam
    KnDet_MeasWinCtl_TStmps_t *TStmps;          // ptr to angle buffer in MCSRam
    uint32 ATOM;                                // # ATOMxWRADDRy that is assigned to IgnH channel
    uint32 MCS;                                 // # MCSxWRADDRy that is assigned to IgnH channel
    uint8 MCSWrSlot;                            // # MCS channel ARU write slot
    uint8 MCSNo;                                // # MCS instance
    uint8 MCSCh;                                // # MCS channel
    uint8 ATOMNo;                               // # ATOM instance
    uint8 ATOMCh;                               // # ATOM channel
} KnDet_MeasWinCfg_t;

typedef struct KnDet_SetGateMeasWinData_s
{
    sint16 MeasWinStrt;
    sint16 MeasWinLen;
    uint8 MeasWinCyl;
} KnDet_SetGateMeasWinData_t;

typedef struct KnDet_SetCalMeasWinData_s
{
    sint16 MeasWinStrt_1;
    sint16 MeasWinLen_1;
    sint16 MeasWinStrt_2;
    sint16 MeasWinLen_2;
    uint8 MeasWinCyl;
} KnDet_SetCalMeasWinData_t;

typedef enum
{
    KnDet_GateIRWinBgn = 0,
    KnDet_GateIRWinAgEnd = 1,
    KnDet_GateIRWinTiEnd = 2,
    KnDet_GateIRError = 3
}KnDet_MeasWinCtlGateIR_t;

typedef enum
{
    KnDet_GateWindow = 0,
    KnDet_CalWindow = 1,
    KnDet_WinEndMarker = 2
}KnDet_MesWinCtlWin_t;

/* function declarations */
extern void KnDet_IniMeasWinCtl(void);
extern void KnDet_StrtMeasWin(void);
extern void KnDet_StopMeasWin(void);
extern uint8 KnDet_SetGateMeasWin(const KnDet_SetGateMeasWinData_t *SGMWData);
extern uint8 KnDet_SetCalMeasWin(const KnDet_SetCalMeasWinData_t *SCMWData);
extern KnDet_MeasWinCtlGateIR_t KnDet_MeasWinCtl_CheckGateIR(void);
extern uint32 KnDet_GetMeasWinTiDiff(void);
extern boolean KnDet_MFIntPlaus(void);

#endif /* KNDET_MEASWINCTL_H_ */
