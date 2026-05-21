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


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"

 /*
 ***************************************************************************************************
 * Variables  (Constants)
 ***************************************************************************************************
 */


__PRAGMA_USE__dsm__50ms_1s__constant__arr8__START
/*  format of translation table input:

    3 2 1 0
    | | |  \_ current LDF (this operation cycle, all inputs)
    | |  \___ failed current driving cycle
    |  \_____ passed current driving cycle
     \_______ last reported LDF (ignores ResetAtIni, removed by clear)
*/
#define DFES_IN_CHKST_CNV_CURLDF_MSK    (0x01)
#define DFES_IN_CHKST_CNV_DRVFAILD_MSK  (0x02)
#define DFES_IN_CHKST_CNV_DRVPASSD_MSK  (0x04)
#define DFES_IN_CHKST_CNV_LSTREPLDF_MSK (0x08)

static const uint8 DFES_mdg1CheckSt2Mx17StCheck[ ] =
{

/* 0000 */
    (DFES_ST_CHECK_OK_INI),

/* 0001; DFES_ST_CHECK_ERR_SET is supported but currently never reached */
    (DFES_ST_CHECK_ERR_SET),

/* 0010; invalid, last reported LDF has been lost */
    (DFES_ST_CHECK_OK_SET),

/* 0011; invalid, last reported LDF has been lost */
    (DFES_ST_CHECK_ERR_SET),

/* 0100 */
    (DFES_ST_CHECK_OK),

/* 0101; invalid, ERR_SET by OperationCycle transition  */
    (DFES_ST_CHECK_ERR_SET),

/* 0110 */
    (DFES_ST_CHECK_OK_HEALED),

/* 0111; invalid, ERR_SET by OperationCycleTransition from OKHealed */
    (DFES_ST_CHECK_ERR_DEB),

/* 1000; ResetAtInit at DrivingCycleTransition */
    (DFES_ST_CHECK_OK_SET),

/* 1001 */
    (DFES_ST_CHECK_ERR_INI),

/* 1010; ResetAtInit at OperationCycleTransition */
    (DFES_ST_CHECK_ERR_DEB),

/* 1011 */
    (DFES_ST_CHECK_ERR_DEB),

/* 1100; invalid, last reported LDF is set, however only passed reported */
    (DFES_ST_CHECK_OK_HEALED),

/* 1101; invalid, last reported LDF is set, however only passed reported */
    (DFES_ST_CHECK_OK_HEALED),

/* 1110; ResetAtInit at OperationCycleTransition */
    (DFES_ST_CHECK_ERR_DEB),

/* 1111 */
    (DFES_ST_CHECK_ERR_DEB),
};
__PRAGMA_USE__dsm__50ms_1s__constant__arr8__END


/**
 ***************************************************************************************************
 * Return Mx17 checkstate corresponding Mdg1 checkstate
 *
 *
 * \param            checkStMdg1
 * \return           corresponding value for Mx17 DFES_stChk
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DFES_GetMx17stChk(uint8 idxEntry)
{
    uint16 checkStMdg1;
    uint8 input;

    checkStMdg1 = DFES_chkSt[idxEntry];
    input = 0x00;

    if ((checkStMdg1 & DFES_CYC_CURLDF_MSK) > 0)
    {
        input |= DFES_IN_CHKST_CNV_CURLDF_MSK;
    }

    if ((checkStMdg1 & DFES_CYC_DRVFAILD_MSK) > 0)
    {
        input |= DFES_IN_CHKST_CNV_DRVFAILD_MSK;
    }

    if ((checkStMdg1 & DFES_CYC_DRVPASSD_MSK) > 0)
    {
        input |= DFES_IN_CHKST_CNV_DRVPASSD_MSK;
    }

    if ((checkStMdg1 & DFES_CYC_LSTREPLDF_MSK) > 0)
    {
        input |= DFES_IN_CHKST_CNV_LSTREPLDF_MSK;
    }

    return(DFES_mdg1CheckSt2Mx17StCheck[input]);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



