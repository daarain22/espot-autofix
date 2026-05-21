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

#include "common.h"
#include "etc_inf.h"
#include "etc_priv.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* Achtung - muss evtl.  vom CoreProc initialisiert werden und somit woanders definiert werden??? */
__PRAGMA_USE__etc__10ms__RAM__x8__START
bool    Etc_IsDynCreated_b;                 /* Storage if the dynamical test was created          */
uint8   Etc_DynTstNumTst_u8;                /* Number of tests in the dyn test                    */
uint8   Etc_DynTst_LastOfs_u8;              /* Storage of the last offset for storing the args    */
__PRAGMA_USE__etc__10ms__RAM__x8__END

/**
 ***************************************************************************************************
 * Creation of the dynamical test.
 *
 * This function is used for creating the dynamical test. Creation means the all tests that shall
 * be used for the dynamical test will be added to the dynamical test list and their need of
 * resources and locking is checked.
 *
 * \param           numTstId_u8     Number of tests that shall be added
 * \param           TstIdLst_pa     Array of the test IDs that shall be added
 * \param           Delay_pu16      Array will delay times for the delay of each test when
 *                                  starting the dynamical test
 * \return          Returns the success of the dyn test creation
 * \retval          ETC_CREATEDYNTEST_OK_U8         Creation of the dynamical test went fine
 * \retval          ETC_CREATEDYNTEST_CNCL_LOCK_U8  Creation not successfull due to locking of the
 *                                                  tests
 * \retval          ETC_CREATEDYNTEST_CNCL_RES_U8   The tests need more resources than are available
 * \retval          ETC_CREATEDYNTEST_CNCL_IDNS_U8  One of the IDs in the list wasn't supported
 ***************************************************************************************************
 */
/* MISRA RULE 81 VIOLATION: object addressed by this pointer might be changed outside this
   function, so must remain "un-const"                                                            */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint8 Etc_CreateDynTst(uint8 numTstId_u8,const Etc_TstId_t *TstIdLst_pa,const uint16 *Delay_pu16)
{
    uint16  i;                              /* Loop variable                                      */
    uint16  j;                              /* Loop variable                                      */
    uint16  retBufSize;                     /* Storage of the needed return value buffer          */
    uint16  argBufSize;                     /* Storage of the needed argument value buffer        */
    uint8   retVal_u8;                      /* Return value                                       */

    /* Init the return value with the positive message                                            */
    retVal_u8   =   ETC_CREATEDYNTEST_OK_U8;

    /* Give Etc_Co_Proc the command to reset the timer */
    Etc_ResetTimer_b = TRUE;


    /* check whether number of tests in dynamically test is equal zero */
    if(numTstId_u8 == 0)
    {
        /* no dynamically test is created - set state */
        retVal_u8 = ETC_CREATEDYNTEST_CNCL_IDNS_U8;
    }
    else
    {
        /* Check if all IDs are supported at all                                                  */
        i = 0;
        while(i < numTstId_u8)
        {
            if((TstIdLst_pa[i].id == 0) || (TstIdLst_pa[i].id > Etc_NumTst_u8))
            {
                /* Unsupported ID, store negative response and stop loop                          */
                retVal_u8 = ETC_CREATEDYNTEST_CNCL_IDNS_U8;
                i = numTstId_u8;
            }
            i++;
        }

        /* Locking check if all IDs are supported                                                 */
        if(retVal_u8 ==  ETC_CREATEDYNTEST_OK_U8)
        {
            i = 0;
            while(i < numTstId_u8)
            {
                j = i + 1;
                while(j < numTstId_u8)
                {
                    if(Etc_TstGetLck(TstIdLst_pa[i].id, TstIdLst_pa[j].id) != FALSE)
                    {
                         /*  Two tests, that are not allowed to run together are found...
                            Set return value to appropriate value and stop loops */
                        retVal_u8 = ETC_CREATEDYNTEST_CNCL_LOCK_U8;
                        /* End loops                                                              */
                        i = numTstId_u8;
                        j = numTstId_u8;
                    }
                    j++;
                }
                i++;
            }
        }

        /* Resource check if no locking                                                           */
        if(retVal_u8 == ETC_CREATEDYNTEST_OK_U8)
        {
            /* Locking loops where successfull, now check the resources                           */
            retBufSize = 0;
            for (i = 0; i < numTstId_u8; i++)
            {
                /* tests with use case Normal could not have return values */
                if( TstIdLst_pa[i].id < Etc_NumTstLegacy_u8)
                {
                    /* Increment the needed size of the return value buffer                           */
                    retBufSize += (uint16)( Etc_TstDatTab_ca[TstIdLst_pa[i].id].numRetValInst_u8 );
                }
            }
            if(retBufSize > Etc_RetValBuf_Size_cu8)
            {
                /* More resources need than available                                             */
                retVal_u8 = ETC_CREATEDYNTEST_CNCL_RES_U8;
            }
            else
            {
                /* First resource check was successfull, no check argument buffer                 */
                argBufSize = 0;
                for (i = 0; i < numTstId_u8; i++)
                {
                    /* tests with use case Normal could not have arguments */
                    if( TstIdLst_pa[i].id < Etc_NumTstLegacy_u8)
                    {
                        /* Increment the needed size of the argument size buffer                       */
                        argBufSize += (uint16)( Etc_TstDatTab_ca[TstIdLst_pa[i].id].numPar_u8 );
                    }
                }
                if(argBufSize > Etc_ArgBuf_Size_cu8)
                {
                    /* More resources needed than available                                       */
                    retVal_u8 = ETC_CREATEDYNTEST_CNCL_RES_U8;
                }
            }
        }

        /* Creating the dynamical test if everything was fine so far                              */
        if(retVal_u8 == ETC_CREATEDYNTEST_OK_U8)
        {
            /* Erase the dyn test request list beforehand                                         */
            for(i = 0; i <= Etc_NumTst_u8; i++ )
            {
                /* 0xFFFF is the default value for the delay time and means the test is not in the
                   list. That means, that a delay time of 65.535 seconds isn't possible           */
                Etc_DynTstReqLst_a[i].DelT_u16   = 0xFFFF;
                Etc_DynTstReqLst_a[i].ArgOfs_u16 = 0xFFFF;
            }

            /* Now, store the information for each test in the list of delay times and
               requested IDs                                                                      */
            i = 0;
            while(i < numTstId_u8)
            {
                /* Store the ID in the ordered list                                               */
                Etc_DynTstReqLst_a[TstIdLst_pa[i].id].DelT_u16   = Delay_pu16[i];

                /* Store the ID in the unordered list for easier access afterwards                */
                Etc_DynTstIds_a[i].id = TstIdLst_pa[i].id;
                i++;
            }

            /* Store information that the dynamical test wast created successfully                */
            Etc_IsDynCreated_b  =   TRUE;

            /* Store number of tests that are assigned to the dynamical test                      */
            Etc_DynTstNumTst_u8    =   numTstId_u8;

            /* Reset the offset counter                                                           */
            Etc_DynTst_LastOfs_u8  =   0UL;
        }
        else
        {
            /* Store information that the dynamical test wasn't created successfully              */
            Etc_IsDynCreated_b  =   FALSE;
        }
    }

    return(retVal_u8);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
