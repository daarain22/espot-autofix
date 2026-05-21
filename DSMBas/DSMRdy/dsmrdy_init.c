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

#include "common.h"
#include "dsmrdy_inf.h"

#ifndef DSMRDY_ENGSPEC_SY
    #error >>>> 'DSMRDY_ENGSPEC_SY' not defined!
#endif

#ifndef CMBTYP_SY
    #error >>>> 'CMBTYP_SY' not defined!
#endif

#ifndef CMBTYP_GS
    #error >>>> 'CMBTYP_GS' not defined!
#endif

#ifndef CMBTYP_DS
    #error >>>> 'CMBTYP_DS' not defined!
#endif

#ifndef DSMRDY_VERS_SC
    #error >>>> 'DSMRDY_VERS_SC' not defined!
#endif

#ifndef ECUTYP_SC
    #error >>>> 'ECUTYP_SC' not defined!
#endif

#ifndef DSMRDY_READONLY
    #error >>>> 'DSMRDY_READONLY' not defined!
#endif

#ifndef DSMRDY_READONLYGRP
    #error >>>> 'DSMRDY_READONLYGRP' not defined!
#endif

#ifndef DSMRDY_STDCONFIG
    #error >>>> 'DSMRDY_STDCONFIG' not defined!
#endif

#ifndef DSMRDY_ENA_FLSYSFORCELABEL_SC
    #error >>>> 'DSMRDY_ENA_FLSYSFORCELABEL_SC' not defined!
#endif

#if (DSMRDY_VERS_SC == 1)
    #ifndef DSMRDY_FLSYSNONCONT
        #error >>>> 'DSMRDY_FLSYSNONCONT' not defined!
    #endif
#endif

#if (DSMRDY_VERS_SC > 1)
  #error >>>> 'DSMRDY_VERS_SC' has an invalid value!
#endif

#if ((DSMRDY_READONLYGRP == 1) && (DSMRDY_STDCONFIG == 0))
  #error >>>> Invalid DSMRdy configuration Std Config disabled and ReadOnly enabled!
#endif

#if ((DSMRDY_VERS_SC == 1) && (DSMRDY_ENGSPEC_SY == 0))
  #error >>>> Invalid DSMRdy configuration 'DSMRDY_ENGSPEC_SY' == 0 and 'DSMRDY_VERS_SC' == 1!
#endif


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

 
#if (ECUTYP_SC == 0)
 
 #if (DSMRDY_VERS_SC == 0)

  /* SAEJ1979 until 2009 change (FlSys_NonCont) */

  #if (DSMRDY_ENGSPEC_SY == 0)

    /* SEAJ1979 until bianual review (engine specific groups) */

    /* internal force masks according ISO / SAE */
    #define DSMRDY_PID01_CLR_MSK    0xFF77EFEFuL
    #define DSMRDY_PID01_SET_MSK    0x00000000uL

    #define DSMRDY_PID41_CLR_MSK    0x0077EFEFuL
    #define DSMRDY_PID41_SET_MSK    0x00000000uL

    /* restrict calibration force masks */
    #define DSMRDY_PID01_CLB_MSK    0x0077EFEFuL
    #define DSMRDY_PID41_CLB_MSK    0x0077EFEFuL

  #else /* (DSMRDY_ENGSPEC_SY == 1) */

    /* SEAJ1979 after bianual review (engine specific groups) */

    #if (CMBTYP_SY == CMBTYP_GS)

      /* sparc ignition engines */

      /* internal force masks according ISO / SAE */
      #define DSMRDY_PID01_CLR_MSK    0xFF07EFEFuL
      #define DSMRDY_PID01_SET_MSK    0x00070000uL

      #define DSMRDY_PID41_CLR_MSK    0x0007EFEFuL
      #define DSMRDY_PID41_SET_MSK    0x00070000uL

      /* restrict calibration force masks */
      #define DSMRDY_PID01_CLB_MSK    0x0000EFEFuL
      #define DSMRDY_PID41_CLB_MSK    0x0000EFEFuL

    #else /* (CMBTYP_SY == CMBTYP_DS) */

      /* compression ignition engines */

      /* internal force masks according ISO / SAE */
      #define DSMRDY_PID01_CLR_MSK    0xFF7FEBEBuL
      #define DSMRDY_PID01_SET_MSK    0x00080000uL

      #define DSMRDY_PID41_CLR_MSK    0x007FEBEBuL
      #define DSMRDY_PID41_SET_MSK    0x00080000uL

      /* restrict calibration force masks */
      #define DSMRDY_PID01_CLB_MSK    0x0077EBEBuL
      #define DSMRDY_PID41_CLB_MSK    0x0077EBEBuL

    #endif /* CMBTYP_SY */

  #endif /* DSMRDY_ENGSPEC_SY */

 #else /* (DSMRDY_VERS_SC == 1) */

  #if ((CMBTYP_SY == CMBTYP_GS) && (DSMRDY_READONLYGRP == 1) && (DSMRDY_STDCONFIG == 1) && (DSMRDY_FLSYSNONCONT == 1))

    /* -> ready-, supported-, enabled and cycle-complete states for */
    /*    FlSys-Group are calculated */
    /* -> calibration-force-masks not active for FlSys-Group */

    /* internal force masks according ISO / SAE */
    #define DSMRDY_PID01_CLR_MSK    0xFF27EFEFuL
    #define DSMRDY_PID01_SET_MSK    0x00050000uL

    #define DSMRDY_PID41_CLR_MSK    0x0027EFEFuL
    #define DSMRDY_PID41_SET_MSK    0x00050000uL

    /* restrict calibration force masks */
    #define DSMRDY_PID01_CLB_MSK    0x0000EFEFuL
    #define DSMRDY_PID41_CLB_MSK    0x0000EFEFuL
    
  #elif ((CMBTYP_SY == CMBTYP_GS) && (DSMRDY_READONLYGRP == 1) && (DSMRDY_STDCONFIG == 1) && (DSMRDY_FLSYSNONCONT == 0))

    /* -> ready-, supported-, enabled and cycle-complete states for */
    /*    FlSys-Group are set by internal mask */
    /* -> calibration-force-masks not active for FlSys-Group */

    /* internal force masks according ISO / SAE */
    #define DSMRDY_PID01_CLR_MSK    0xFF07EFEFuL
    #define DSMRDY_PID01_SET_MSK    0x00070000uL

    #define DSMRDY_PID41_CLR_MSK    0x0007EFEFuL
    #define DSMRDY_PID41_SET_MSK    0x00070000uL

    /* restrict calibration force masks */
    #define DSMRDY_PID01_CLB_MSK    0x0000EFEFuL
    #define DSMRDY_PID41_CLB_MSK    0x0000EFEFuL

  #elif ((CMBTYP_SY == CMBTYP_GS) && (DSMRDY_READONLYGRP == 0))

    /* -> ready-, supported-, enabled and cycle-complete states for */
    /*    FlSys-Group are calculated */
    /* -> calibration-force-masks active for FlSys-Group */

    /* internal force masks according ISO / SAE */
    #define DSMRDY_PID01_CLR_MSK    0xFF27EFEFuL
    #define DSMRDY_PID01_SET_MSK    0x00050000uL

    #define DSMRDY_PID41_CLR_MSK    0x0027EFEFuL
    #define DSMRDY_PID41_SET_MSK    0x00050000uL

    /* restrict calibration force masks */
    #define DSMRDY_PID01_CLB_MSK    0x0022EFEFuL
    #define DSMRDY_PID41_CLB_MSK    0x0022EFEFuL

  #elif ((CMBTYP_SY == CMBTYP_DS) && (DSMRDY_READONLYGRP == 1) && (DSMRDY_STDCONFIG == 1) && (DSMRDY_FLSYSNONCONT == 1))

    /* -> ready-, supported-, enabled and cycle-complete states for */
    /*    FlSys-Group are calculated */
    /* -> calibration-force-masks not active for FlSys-Group */

    /* internal force masks according ISO / SAE */
    #define DSMRDY_PID01_CLR_MSK    0xFF7FEBEBuL
    #define DSMRDY_PID01_SET_MSK    0x00080000uL

    #define DSMRDY_PID41_CLR_MSK    0x007FEBEBuL
    #define DSMRDY_PID41_SET_MSK    0x00080000uL

    /* restrict calibration force masks */
    #define DSMRDY_PID01_CLB_MSK    0x0055EBEBuL
    #define DSMRDY_PID41_CLB_MSK    0x0055EBEBuL

  #elif ((CMBTYP_SY == CMBTYP_DS) && (DSMRDY_READONLYGRP == 1) && (DSMRDY_STDCONFIG == 1) && (DSMRDY_FLSYSNONCONT == 0))

    /* -> ready-, supported-, enabled and cycle-complete states for */
    /*    FlSys-Group are set by internal mask */
    /* -> calibration-force-masks not active for FlSys-Group */

    /* internal force masks according ISO / SAE */
    #define DSMRDY_PID01_CLR_MSK    0xFF5FEBEBuL
    #define DSMRDY_PID01_SET_MSK    0x000A0000uL

    #define DSMRDY_PID41_CLR_MSK    0x005FEBEBuL
    #define DSMRDY_PID41_SET_MSK    0x000A0000uL

    /* restrict calibration force masks */
    #define DSMRDY_PID01_CLB_MSK    0x0055EBEBuL
    #define DSMRDY_PID41_CLB_MSK    0x0055EBEBuL

  #elif ((CMBTYP_SY == CMBTYP_DS) && (DSMRDY_READONLYGRP == 0))

    /* -> ready-, supported-, enabled and cycle-complete states for */
    /*    FlSys-Group are calculated */
    /* -> calibration-force-masks active for FlSys-Group */

    /* internal force masks according ISO / SAE */
    #define DSMRDY_PID01_CLR_MSK    0xFF7FEBEBuL
    #define DSMRDY_PID01_SET_MSK    0x00080000uL

    #define DSMRDY_PID41_CLR_MSK    0x007FEBEBuL
    #define DSMRDY_PID41_SET_MSK    0x00080000uL

    /* restrict calibration force masks */
    #define DSMRDY_PID01_CLB_MSK    0x0077EBEBuL
    #define DSMRDY_PID41_CLB_MSK    0x0077EBEBuL

  #else

    /* This case must not happen. Invalid configuration! Stop compiler */
    #error >>>> Invalid DSMRdy configuration.

  #endif

 #endif /* DSMRDY_VERS_SY */
 
#elif (ECUTYP_SC > 0)
    /* Relaxation of calibration force mask when (ECUTYP_SC > 0) */
    /* for "Misfire" "Fuel System" "Comprehensive Component"     */
   
    /* SEAJ1979 until bianual review (engine specific groups) */

    /* internal force masks according ISO / SAE */
    #define DSMRDY_PID01_CLR_MSK    0xFF77EFEFuL
    #define DSMRDY_PID01_SET_MSK    0x00000000uL

    #define DSMRDY_PID41_CLR_MSK    0x0077EFEFuL
    #define DSMRDY_PID41_SET_MSK    0x00000000uL

    /* restrict calibration force masks */
    #define DSMRDY_PID01_CLB_MSK    0x0077EFEFuL
    #define DSMRDY_PID41_CLB_MSK    0x0077EFEFuL

#endif  /* ECUTYP_SC */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Initialize DSM Readiness
 *
 * purpose :   This process will initialize all the required Readiness data.
 *
 *             Readiness is stored in nonvolatile RAM. Due to negative logic (1 = not ready,
 *             0 = ready) the initialization is not zero. The init function has to guarantee a
 *             correct init value for ECU first initialization or invalid ENVRAM values.
 *
 * notes   :
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void  DSMRdy_Init (void)
{
    DSMRdy_InitGrpSupport();

    /* check for valid ENVRAM emulated non-volatile RAM */
    /* check for valid ENVRAM emulated non-volatile RAM */
    if (DSMRdy_EnvRamInvld() != 0u)
    {
        /* ENVRAM is invalid und must be initialized */
        DSMRdy_ClearProc();
    }

#if (DSMRDY_SUPPID41_SY > 0)
    /* init state variable of PID41 completed to 1 */
    /* Initialise all existing group bits to 1                */
    /* Lock is not required here, since we do not assume any  */
    /* concurrency during system initialization.              */
    DSMRdy_stGrpAct  = ((uint16)(1uL << (DSMRDY_NUM_ALL_GRP+1u))) - 1u; /* init all existing group bits to 1    */
#endif

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Calculate support information for Readiness
 *
 * This function will calculate the support status of all Readiness groups.
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void  DSMRdy_InitGrpSupport (void)
{
    uint idxGrp;
    uint startGrpDFC;
    uint endGrpDFC;
    uint idxDFC;
    uint numDFC;

    DSMRdy_UpdtCalPt();            /* update pointer to calibration                               */

    /* reset because also called from DSMRdy_ClearProc() */
    DSMRdy_stGrpSup = 0;

    for (idxGrp = 0; idxGrp < DSMRDY_NUM_ALL_GRP; idxGrp++)
    {
        startGrpDFC = DSMRdy_ctGrpOffs[idxGrp];
        endGrpDFC   = DSMRdy_ctGrpOffs[(idxGrp+1u)];

#if (DSM_CONF_SUP_DSMRDY_CT > 0)
        /* reset because also called from DSMRdy_ClearProc() */
        DSMRdy_Ct[(DSMRDY_MP_OFFSET_SUP + idxGrp)] = 0u;
#endif

        for (idxDFC = startGrpDFC; idxDFC < endGrpDFC; idxDFC++)
        {
            numDFC = DSMRdy_adAsgnDFC2Grp[idxDFC];


            if(   (numDFC > DFC_UNUSED)
                &&((uint16)numDFC < DSM_ctCfgDFCMax)
                /* support variant coding via class */
                /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects, only status query */
                &&(DFES_GetOBDRelevance(numDFC) > 0u)
                /* no static disable */
				/* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects, only status query */
                &&(!SrvB_GetBitU32_B(((uint32)DFC_GetCtlDisableMsk(numDFC)),DFC_DISBL_MSK_DFC_UNUSED_POS))
                /* DFC independent from ECU Id or current ECU Id selected */
				/* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects, only status query */
                &&(   (DFC_GetCtlMSSelect(numDFC) == FALSE)
                /* MISRA RULE 13.5 VIOLATION: The right hand operand contains no side effects, only status query */
                   || ((uint)DFC_GetCtlMSECUId(numDFC) == DFC_GetECUId()) )
              )
            {

#if (DSM_CONF_SUP_DSMRDY_CT > 0)
                DSMRdy_Ct[(DSMRDY_MP_OFFSET_SUP + idxGrp)] += 1u;
#endif
                /* set the assigned supported bit */
                SrvB_SetBitU16(&DSMRdy_stGrpSup, idxGrp);
            }
        }
    }

    /* Initialize Force Masks depending on configuration */

    /* internal force masks according ISO / SAE */
    DSMRdy_Pid01_Clr_Msk_u32 = DSMRDY_PID01_CLR_MSK;
    DSMRdy_Pid01_Set_Msk_u32 = DSMRDY_PID01_SET_MSK;
    DSMRdy_Pid41_Clr_Msk_u32 = DSMRDY_PID41_CLR_MSK;
    DSMRdy_Pid41_Set_Msk_u32 = DSMRDY_PID41_SET_MSK;

    /* restrict calibration force masks */
    DSMRdy_Pid01_Clb_Msk_u32 = DSMRDY_PID01_CLB_MSK;
    DSMRdy_Pid41_Clb_Msk_u32 = DSMRDY_PID41_CLB_MSK;

#if ((DSMRDY_VERS_SC > 0) && (ECUTYP_SC == 0))

    /* Special handling for Fuel System group:
     *  If Fuel System group is detected as not supported
     *  (that means group is empty or all DFCs are disabled or not OBD relevant)
     *  it must be forced as ready & supported / ready & enabled
     */
    if (    /* Check if FuelSystem group detected as not supported */
            (SrvB_GetBitU16_B(DSMRdy_stGrpSup, DSMRDY_FLSYS_GRP_POS) == FALSE)

#if (DSMRDY_ENA_FLSYSFORCELABEL_SC > 0)

            /* Check if forcing of FuelSystem group requested by calibration */
            || (DSMRdy_FlSysForceReady_C > 0u)

#endif
       )
    {
       /* Fuel System Group is detected as not supported or old calculation rules are
        * enforced by calibration. Change force masks to set FuelSystem group to
        * ready & supported / ready & enabled in each case.
        */

       /* Set FlSys bits in Clb Mask to 0 - no forcing by calibration */
       DSMRdy_Pid01_Clb_Msk_u32 &= DSMRDY_CLR_FLSYS_BITS_MSK;
       DSMRdy_Pid41_Clb_Msk_u32 &= DSMRDY_CLR_FLSYS_BITS_MSK;

       /* Set FlSys to ready & supported / ready & enabled */
       DSMRdy_Pid01_Clr_Msk_u32 = (DSMRdy_Pid01_Clr_Msk_u32 & DSMRDY_CLR_FLSYS_BITS_MSK) | 
                                  DSMRDY_SET_FLSYS_RDY_SUPENA_MSK;

       DSMRdy_Pid01_Set_Msk_u32 = (DSMRdy_Pid01_Set_Msk_u32 & DSMRDY_CLR_FLSYS_BITS_MSK) |
                                  DSMRDY_SET_FLSYS_RDY_SUPENA_MSK;
                                  
       DSMRdy_Pid41_Clr_Msk_u32 = (DSMRdy_Pid41_Clr_Msk_u32 & DSMRDY_CLR_FLSYS_BITS_MSK) |
                                  DSMRDY_SET_FLSYS_RDY_SUPENA_MSK;
       
       DSMRdy_Pid41_Set_Msk_u32 = (DSMRdy_Pid41_Set_Msk_u32 & DSMRDY_CLR_FLSYS_BITS_MSK) |
                                  DSMRDY_SET_FLSYS_RDY_SUPENA_MSK;
    }

#endif

#if (DSMRDY_SUPPID41_SY > 0)
    /* DSMRdy_xPId41 is initialized with support information so that */ 
    /* lock can be computed for suppported groups alone */
    /* Lock act cycle bits Byte B */
    /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
    SrvB_SetBitField(DSMRdy_xPId41
                   , DSMRDY_BYTEB_LOCK_DEST_POS
                   , DSMRDY_BYTEB_SRC_LEN
                   , SrvB_GetBitFieldU16(DSMRdy_stGrpSup
                                    , DSMRDY_BYTEB_SRC_POS
                                    , DSMRDY_BYTEB_SRC_LEN));

    /* Lock act. cycle bits Byte D */
    /* MISRA RULE 43 VIOLATION:  direct bit manipulation */
    SrvB_SetBitField(DSMRdy_xPId41
                   , DSMRDY_BYTECD_LOCK_DEST_POS
                   , DSMRDY_BYTECD_SRC_LEN
                   , SrvB_GetBitFieldU16(DSMRdy_stGrpSup
                                    , DSMRDY_BYTECD_SRC_POS
                                    , DSMRDY_BYTECD_SRC_LEN));
                                    
#endif
}                                           
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
