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

#include "common.h"              /* Common header file                                            */
#include "mrly_vld2lcy_inf.h"         /* Interfaces header file for atomic component MRly_VD           */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
 
 /*for range limiter*/
#define MIN_LIMIT 0X00
#define MAX_LIMIT 0xFF
/**************************************************************************************************/
/*                                                                                                */
/* INTERNAL VARIABLES:                                                                            */
/*                                                                                                */
/**************************************************************************************************/


/**************************************************************************************************/
/*                                                                                                */
/* EXTERNAL VARIABLES:                                                                            */
/*                                                                                                */
/**************************************************************************************************/


/**************************************************************************************************/
/*                                                                                                */
/* LOCAL STATIC FUNCTIONS (no prototype in element header):                                       */
/*                                                                                                */
/**************************************************************************************************/

/**************************************************************************************************/
/* Function Name        : MRly_VD_Proc_Ini()                                                      */
/* Function description : this process does the following:                                        */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                                                                                                */
/**************************************************************************************************/

/* Initialisation Process                                                                         */
void MRly_VD_Proc_Ini(void)
{

    #if ((PERMSPLYSYS_SY == 0)||(SYC_CAL_PERMSPLYSYS_SY == 1))
    static uint8 MRly_ctErlyOpng_temp;
    #endif

    /*copy MRly status*/
    copy_mrly_status();

    #if ((PERMSPLYSYS_SY == 0)||(SYC_CAL_PERMSPLYSYS_SY == 1))
    if (rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetLastError()==RBA_SYC_OBSERVATIONCOUNTER_ERROR_NO_ERROR)
    {
        MRly_ctErlyOpng_temp = (uint8)rba_SyC_ObservationCounter_IrrSwOffTrigEngRun_GetValue();
		/*to limit the range to 255*/
		MRly_ctErlyOpng = SrvB_RangeLimiter_U8(MRly_ctErlyOpng_temp,MIN_LIMIT,MAX_LIMIT);

    }
    else
    {
        MRly_ctErlyOpng = 0;

    }
    #endif

}


/**************************************************************************************************/
/* Function Name        : MRly_VD_Proc()                                                          */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                                                                                                */
/* Return value         : Name                 Description                                        */
/*                                                                                                */
/**************************************************************************************************/


/* Process body */
void MRly_VD_Proc(void)
{
    /* update the main relay status message */
    /*copy MRly status*/
    copy_mrly_status();
}
