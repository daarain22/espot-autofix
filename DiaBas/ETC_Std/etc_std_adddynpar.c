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
__PRAGMA_USE__etc__10ms__RAM__x8__START
bool Etc_DynTstRdy_b;                   /* Status of dynamical test. TRUE means that all parameters
                                           are sampled and the dyn test is  ready to run          */
__PRAGMA_USE__etc__10ms__RAM__x8__END

/**
 ***************************************************************************************************
 * Function for adding the parameter values for the dynamical test.
 *
 * This function is used for storing the arguments for each test that is selected for the
 * dynamical test. Etc_CreateDynTst must have been run successfully beforehand!!
 *
 * \param       TstId       Test ID that the parameters are refered to
 * \param       Par_pu8     Parameters for this test
 * \return      Returns the success state of adding the parameters
 * \retval      ETC_ADDDYNPAR_OK_U8             All parameter were given
 * \retval      ETC_ADDDYNPAR_CNCL_NODYNTST_U8  No dynamical test at all was created
 * \retval      ETC_ADDDYNPAR_CNCL_MISPAR_U8    Still parameter missing
 * \retval      ETC_ADDDYNPAR_CNCL_ID_NS_U8     Not supported ID
 * \retval      ETC_ADDDYNPAR_CNCL_ID_ND_U8     ID not assigned for dynamical test
 * \retval      ETC_ADDDYNPAR_CNCL_NULLPTR_U8   Pointer to parameters was NULL pointer
 ***************************************************************************************************
 */
/* MISRA RULE 81 VIOLATION: object addressed by this pointer might be changed outside this
   function, so must remain "un-const" */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint8 Etc_AddDynPar(const Etc_TstId_t *TstId,const uint8 *Par_pu8)
{
    uint8   retVal_u8;              /* Return value of this function                              */
    uint8   i;                      /* Loop variable                                              */
    bool    brkLoop_b;              /* Break flag for the for - loops                             */

    /* Init of the return value                                                                   */
    retVal_u8 = ETC_ADDDYNPAR_OK_U8;

    /* Give Etc_Co_Proc the command to reset the timer */
    Etc_ResetTimer_b = TRUE;

    if(Etc_IsDynCreated_b == FALSE)
    {
        /* dynamical test wasn't successfully created beforehand                                  */
        retVal_u8 = ETC_ADDDYNPAR_CNCL_NODYNTST_U8;
    }
    else
    {
        /* The dynamical test was created beforehand, go ahead...                                 */
        if( (TstId->id > Etc_NumTst_u8) || (TstId->id == 0) )
        {
            /* Test ID isn't supported                                                            */
            retVal_u8 = ETC_ADDDYNPAR_CNCL_ID_NS_U8;
        }
        else
        {
            if(Etc_DynTstReqLst_a[TstId->id].DelT_u16 == 0xFFFF)
            {
                /* A test ID that is not assigned in the dynamical test was passed                */
                retVal_u8 = ETC_ADDDYNPAR_CNCL_ID_ND_U8;
            }
            else
            {
                if(Par_pu8 == NULL)
                {

                    /* NULL pointer was given to argument array                                   */
                    retVal_u8 = ETC_ADDDYNPAR_CNCL_NULLPTR_U8;
                }
                else
                {
                    /* only tests with use case LEGACY could have parameter */
                    if( (TstId->id <  Etc_NumTstLegacy_u8) && (Etc_TstDatTab_ca[TstId->id].numPar_u8 != 0) )
                    {
                        /* ID is supported and in the dynamical test. Now store the parameters    */
                        /* Store the offset of the arguments for this test in the argument array  */

                        /* Add all arguments                                                      */
                        for (i = 0; i < Etc_TstDatTab_ca[TstId->id].numPar_u8; i++)
                        {
                            Etc_ArgBuf_a[i + Etc_DynTst_LastOfs_u8] = Par_pu8[i];
                        }
                        /* Set the offset in the argument buffer                                      */
                        Etc_DynTstReqLst_a[TstId->id].ArgOfs_u16 = Etc_DynTst_LastOfs_u8;
                        Etc_DynTst_LastOfs_u8 += Etc_TstDatTab_ca[TstId->id].numPar_u8;
                    }

                    /* Check whether all tests did receive their arguments already                */
                    brkLoop_b = FALSE;

                    /* Enginge test of type Normal never have parameter */
                    for (i = 0; ((i < Etc_NumTstLegacy_u8) && (brkLoop_b == FALSE)); i++)
                    {
                        if((Etc_DynTstReqLst_a[i].DelT_u16 != 0xFFFF) &&
                           (Etc_DynTstReqLst_a[i].ArgOfs_u16 == 0xFFFF))
                        {
                            /* If test will be added to dyn test DelT_u16 of this test is not equal 0xFFFF */
                            /* Only test with parametern have to be checked whether parameterare missing */
                            if (Etc_TstDatTab_ca[i].numPar_u8 != 0)
                            {
                                /* If one of the tests still has the default offset, then return to the
                                   user that he/she still needs to hand over arguments for some tests */
                                retVal_u8 = ETC_ADDDYNPAR_MISSPAR_U8;
                                /* Stop search                                                        */
                                brkLoop_b = TRUE;
                            }
                        }
                    }
                }
            }
        }
    }
    if(retVal_u8 == ETC_ADDDYNPAR_OK_U8)
    {
        /* All parameters for the dyn test are sampled -> give readiness status                   */
        Etc_DynTstRdy_b = TRUE;
    }

    return(retVal_u8);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
