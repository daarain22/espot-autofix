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

#ifndef _MRLY_VD_INL_H
#define _MRLY_VD_INL_H


LOCAL_INLINE void copy_mrly_status(void);

LOCAL_INLINE void copy_mrly_status(void)
{
    bool stmrly_b;
    bool stdiag_b;
    uint8 stDSQ;    /* main relay status  */
    MRly_st = (bool)((rba_MRly_Ctrl_Get()== rba_MRly_Ctrl_Close_e)? (TRUE):(FALSE));

    stmrly_b = (bool)((rba_MRly_Sens_Get()==rba_MRly_Sens_IsClosed_e)?(TRUE):(FALSE));
    stdiag_b = (bool)((rba_MRly_Diag_GetDiagStatus()== rba_MRly_Diag_Finished_e)?(TRUE):(FALSE));

    SrvB_PutBitU8(&MRly_stAct, MRLY_ST_BP, stmrly_b);
    SrvB_PutBitU8(&MRly_stAct, MRLY_DIAG_ST_BP, stdiag_b);

    stDSQ = (stmrly_b)?DSM_QUAL_0:DSM_QUAL_15;
    DSM_RepSignalQuality(DSQ_MRly,stDSQ);
}

#endif
