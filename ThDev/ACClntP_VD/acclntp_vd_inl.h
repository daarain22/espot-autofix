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
/**
 ***************************************************************************************************
 * \moduledescription
 *                      Inline header of VD for AC coolent pressure sensor DE.
 *
 * \scope               [INTERN]
 ***************************************************************************************************
 */

#ifndef _ACCLNTP_VD_INL_H
#define _ACCLNTP_VD_INL_H

#if (((ACCLNTP_SENSTYP_SY == 0) || (ACCLNTP_SENSTYP_SY == 2)))  // ACCLNTP_SENSTYP_SY == ADCIN,  Value reading from ADC senor
    /*
     ***********************************************************************************************
     * Implementation
     ***********************************************************************************************
     */

    #if (ACCLNTP_VD_INLINE_ENABLE != 0)
      #define ACCLNTP_VD_INLINE LOCAL_INLINE     /* inline implementation for ACClntP DD on  */
    #else
      #define ACCLNTP_VD_INLINE                       /* inline implementation for ACClntP DD off */
    #endif

    /* Function Prototypes*/
    ACCLNTP_VD_INLINE sint16 ACClntP_VDModel(uint8 *) ;
    ACCLNTP_VD_INLINE uint8 ACClntP_DDGet_Err(void) ;

    #ifdef __ACCLNTP_VD_C

    /**********************************************************************************************/
    /* Function Name        : ACClntP_VDModel(uint8 *stSig)                                       */
    /* Function description : Model to calculate the Coolant temperature                          */
    /*                        "Platform implementation does not support                           */
    /* Input parameters     : Name                 Description                                    */
    /*                        *stSig               Pointer to update signal quality               */
    /* Return value         : Name                 Description                                    */
    /**********************************************************************************************/

    ACCLNTP_VD_INLINE sint16 ACClntP_VDModel(uint8 *stSig)
    {
       /* As the model value calculation is not available update the signal quality as
       DSM_QUAL_ALL_OK and return null */
       *stSig = DSM_QUAL_ALL_OK;
       return NULL;
    }


    /* Inline function to return the error state for the new DevLib TransStage function*/
    ACCLNTP_VD_INLINE uint8 ACClntP_DDGet_Err(void)
    {
         uint8 stErr ; /*local variable to store the error status*/
         stErr = 0 ;

         /* Temporary defect ? */
         if (!DSM_GetDscPermission(FId_AirCClntPFrzVal))
         {
            /* Final defect ? */
             if (!DSM_GetDscPermission(FId_AirCClntPRplVal))
             {
                 SrvB_SetBit(stErr, FINAL_DEFECT);
             }

             SrvB_SetBit(stErr, TEMP_DEFECT);

         }

        return stErr ;
    }

    #endif
#endif  // ACCLNTP_SENSTYP_SY == ADCIN,  Value reading from ADC senor
#endif
