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
 * $Filename$
 *
 * $Author$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User$
 * $Date______:$
 * $Class_____:$
 * $Name$
 * $Variant___:$
 * $Revision$
 * $Typ$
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

#include "core_env.h"
#include "dsm_conf_inf.h"
#include "dsched_inf.h"
#include "dsm_conf_dat.h"

#include "coeng.h"
#include "MILLmp_VD.h"


#ifndef GDI_SY
    #error >>>> 'GDI_SY' undefined !
#endif
#ifndef DFC_CTLDISBLLAYOUT_SY
  #error >>>> 'DFC_CTLDISBLLAYOUT_SY' undefined!
#endif
#ifndef DFC_CTLMSKBYTES_SY
  #error >>>> 'DFC_CTLMSKBYTES_SY' undefined!
#endif
#ifndef DFC_DISBLMSKBYTES_SY
  #error >>>> 'DFC_DISBLMSKBYTES_SY' undefined!
#endif
#ifndef DSMDUR_MIL_GLB_SY
  #error >>>> 'DSMDUR_MIL_GLB_SY' undefined!
#endif

#ifndef DFES_PDTC_SY
  #error >>>> 'DFES_PDTC_SY' undefined!
#endif

#ifndef DSCHED_COEOM_SY
  #error >>>> 'DSCHED_COEOM_SY' undefined!
#endif
#if DSCHED_COEOM_SY != GDI_SY
  #error >>>> 'DSCHED_COEOM_SY' has to be equal 'GDI_SY' within GS projects!
#endif

#ifndef CMBTYP_SY
  #error >>>> 'CMBTYP_SY' undefined!
#endif
#ifndef CMBTYP_DS
  #error >>>> 'CMBTYP_DS' undefined!
#endif

#ifndef SY_PTO
  #error >>>> 'SY_PTO' undefined!
#endif

#ifndef IUMPR_SY
  #error >>>> 'IUMPR_SY' undefined!
#endif

#ifndef DIUMPR_EVAPDEN_SY
  #error >>>> 'DIUMPR_EVAPDEN_SY' undefined!
#endif

#ifndef HESRV_HETYP_SY
  #error >>>> 'HESRV_HETYP_SY' undefined!
#endif

#ifndef HESRV_MASTERSLAVE
  #error >>>> 'HESRV_MASTERSLAVE' undefined!
#endif

#ifndef HEVTYP_SY
  #error >>>> 'HEVTYP_SY' undefined!
#endif

#ifndef HEVCHGR_SY
  #error >>>> 'HEVCHGR_SY' undefined!
#endif


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* GDI-Mode specific conventions */
#if (GDI_SY != 0)
    #define MSK_HKS_HSP         0x00C0          /* Bit6 or Bit7 is set <=> HSP or HKS is active */
    #define MSK_NOHOM           0xFFFE          /* Allow for all Bits except Bit0 <=> disable HOM-Bit */

    /* Reset Bit0, if Bit6 or Bit7 is set */
    #define BAmode_uni(mode_in) (((mode_in) & (MSK_HKS_HSP))?(((uint)(mode_in)) & (MSK_NOHOM)):((uint)(mode_in)))
#endif

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
 
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_Conf_Copy_Proc_Ini(void);
void DSM_Conf_Copy_Proc_20ms(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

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

__PRAGMA_USE__dsm__20ms__RAM__x32__START
static sint32 DSM_lDst;
#if ((IUMPR_SY > 0) && (DIUMPR_EVAPDEN_SY > 0) && (HEVCHGR_SY > 0))
static sint32 DSM_tiPrpSysOff;
#endif
static uint32 DSM_CoEngtiNormalOBD;
__PRAGMA_USE__dsm__20ms__RAM__x32__END
__PRAGMA_USE__dsm__20ms__RAM__x16__START
static sint16 DSM_tEngDS;
static sint16 DSM_tEnv;
static sint16 DSM_pEnv;
static sint16 DSM_vVeh;
static sint16 DSM_rAPP;
#if (DSCHED_COEOM_SY != 0)
static uint16 DSM_stCoOpMode;
#endif
static uint16 DSM_stCoPrmsOpMode;
__PRAGMA_USE__dsm__20ms__RAM__x16__END
__PRAGMA_USE__dsm__20ms__RAM__x8__START
static uint8 DSM_ECUId;
static uint8 DSM_bStFuncTst;
static bool DSM_bInstableStatus;
#if (DSMDUR_MIL_GLB_SY > 0)
static bool DSM_bExtMILOnRequ;
#endif 
#if ((IUMPR_SY > 0) && (HEVTYP_SY  > 0))
static bool DSM_stFuEngOp;
#endif
__PRAGMA_USE__dsm__20ms__RAM__x8__END
__PRAGMA_USE__dsm__20ms__RAM__x1__START
static bit DSM_stStrEnd;
#if (SY_PTO > 0)
static bit DSM_stPTO;
#endif
__PRAGMA_USE__dsm__20ms__RAM__x1__END



/**
 ***************************************************************************************************
 * Ini Proc for the messages to be copied to local global variables.
 * The APIs will now use the local copies instead of using the messages directly.
 * This is being done to acheive data consistency when the function is called in processes
 * with different priority.
 *
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
 
/* Care should be taken , such that the changes done in the below DSM_Conf_Copy_Proc_Ini must also updated in DSM_Conf_Copy_Proc_20ms */  
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_Conf_Copy_Proc_Ini(void)
{
    /* copy the messages to corresponding local global variables */
	
	/* DFC_GetECUId(void)*/
	#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
		/* If 2 ECU systems are enabled then MASTER ECU or slave ECU information is provided from the message HESrv_stMSid */
		DSM_ECUId = HESrv_stMSid ;                              
    #else
		/* Default value for ECUType, replace with real values: */
		DSM_ECUId = 0;
	#endif
	
	/* DSMAUX_GetTClnt(void)*/
    DSM_tEngDS = CEngDsT_t;  
	
	/* DSM_GetTEnv(void) */	
    DSM_tEnv = EnvT_t;  
	
	/* DSM_GetPEnv(void)*/	
    DSM_pEnv = EnvP_p;  
	
	/* DSM_GetVVeh(void)*/	
    DSM_vVeh = VehV_v;    
	
	/* DSM_GetRAPP(void)*/	
    DSM_rAPP = APP_r;     
	
	/* DSCHED_GetCoOpMode(void)*/	
    #if (DSCHED_COEOM_SY != 0)
		/* Value for GS standard configuration. */
		#if (GDI_SY != 0)
			DSM_stCoOpMode = (uint16)BAmode_uni(CoEOM_stOpMAct);
		#else
			DSM_stCoOpMode = 0xFFFF ;
		#endif
    #endif
	
	/* DSCHED_GetCoPrmsOpMode(void)*/
	#if (GDI_SY != 0) 
	    /* Value for GS standard configuration. */
		DSM_stCoPrmsOpMode = (uint16)CoEOM_stOpMPos;   
	#else
		DSM_stCoPrmsOpMode = 0xFFFF ;	
	#endif
	
	/* DSCHED_GetInstableStatus(void)*/
	#if (GDI_SY != 0) 
		/* Value for GS standard configuration. */	
		DSM_bInstableStatus = (bool)CoEOM_bTransActv;  
	#else
		DSM_bInstableStatus = 0 ;		
	#endif
	
	/* DSM_GetStStrtEnd(void)*/
    DSM_stStrEnd = CoEng_bObdTmrInctg;  
    
	/* DSCHED_GetStFuncTst(void) */
	#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) 
		#if (DSM_DSM2SG_SY > 0)
			/* Value for GS standard configuration. Values are project dependent */
			DSM_bStFuncTst = (uint8)(Com_bFuncTstReq | BasSvr_bFuncTstReq);
		#else
			DSM_bStFuncTst = 0;
		#endif
	#else
		DSM_bStFuncTst = (BasSvr_bFuncTstReq);
	#endif
	
	
    DSM_lDst = GlbDa_lTotDst;                       /* DSMDur_GetDist(void)                             */
    DSM_CoEngtiNormalOBD = CoEng_tiNormalOBD;               /* DSMDur_GetTi(void)                               */
	#if (DSMDUR_MIL_GLB_SY > 0)
	DSM_bExtMILOnRequ = (MILLmp_VD_GetExtRequ() > 0);
	#endif
    #if (SY_PTO > 0)
    DSM_stPTO = PTOCtl_bEgd;                                /* DSM_GetPTOActv(void)                             */
    #endif
    #if ((IUMPR_SY > 0) && (HEVTYP_SY  > 0))
    DSM_stFuEngOp = 
    /* no platform implementation for hybrid projects possible  *
     * this function has to be implemented project specific      */
    #error >>>> 'HEVTYP_SY' >0 not supported!
    #endif
    #if ((IUMPR_SY > 0) && (DIUMPR_EVAPDEN_SY > 0) && (HEVCHGR_SY > 0))
    DSM_tiPrpSysOff = 
    /* no plattform implementation for hybrid projects possible  *
     * this function has to be implemented project specific      */
    #error >>>> 'HEVCHGR_SY' >0 not supported!
    #endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * 20ms Proc for the messages to be copied to local global variables.
 * The APIs will now use the local copies instead of using the messages directly.
 * This is being done to acheive data consistency when the function is called in processes
 * with different priority.
 *
 *
 * \param      void
 * \return     void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
 
/* Care should be taken , such that the changes done in the below DSM_Conf_Copy_Proc_20ms must also updated in DSM_Conf_Copy_Proc_Ini */  
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_Conf_Copy_Proc_20ms(void)
{
    /* copy the messages to corresponding local global variables */
	
	/* DFC_GetECUId(void)*/
	#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
		/* If 2 ECU systems are enabled then MASTER ECU or slave ECU information is provided from the message HESrv_stMSid */
		DSM_ECUId = HESrv_stMSid ;                              
    #else
		/* Default value for ECUType, replace with real values: */
		DSM_ECUId = 0;
	#endif
	
	/* DSMAUX_GetTClnt(void)*/
    DSM_tEngDS = CEngDsT_t;  
	
	/* DSM_GetTEnv(void) */	
    DSM_tEnv = EnvT_t;  
	
	/* DSM_GetPEnv(void)*/	
    DSM_pEnv = EnvP_p;  
	
	/* DSM_GetVVeh(void)*/	
    DSM_vVeh = VehV_v;    
	
	/* DSM_GetRAPP(void)*/	
    DSM_rAPP = APP_r;     
	
	/* DSCHED_GetCoOpMode(void)*/	
    #if (DSCHED_COEOM_SY != 0)
		/* Value for GS standard configuration. */
		#if (GDI_SY != 0)
			DSM_stCoOpMode = (uint16)BAmode_uni(CoEOM_stOpMAct);
		#else
			DSM_stCoOpMode = 0xFFFF ;
		#endif
    #endif
	
	/* DSCHED_GetCoPrmsOpMode(void)*/
	#if (GDI_SY != 0) 
	    /* Value for GS standard configuration. */
		DSM_stCoPrmsOpMode = (uint16)CoEOM_stOpMPos;   
	#else
		DSM_stCoPrmsOpMode = 0xFFFF ;	
	#endif
	
	/* DSCHED_GetInstableStatus(void)*/
	#if (GDI_SY != 0) 
		/* Value for GS standard configuration. */	
		DSM_bInstableStatus = (bool)CoEOM_bTransActv;  
	#else
		DSM_bInstableStatus = 0 ;		
	#endif
	
	/* DSM_GetStStrtEnd(void)*/
    DSM_stStrEnd = CoEng_bObdTmrInctg;  
    
	/* DSCHED_GetStFuncTst(void) */
	#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) 
		#if (DSM_DSM2SG_SY > 0)
			/* Value for GS standard configuration. Values are project dependent */
			DSM_bStFuncTst = (uint8)(Com_bFuncTstReq | BasSvr_bFuncTstReq);
		#else
			DSM_bStFuncTst = 0;
		#endif
	#else
		DSM_bStFuncTst = (BasSvr_bFuncTstReq);
	#endif
	
	
    DSM_lDst = GlbDa_lTotDst;                       /* DSMDur_GetDist(void)                             */
    DSM_CoEngtiNormalOBD = CoEng_tiNormalOBD;               /* DSMDur_GetTi(void)                               */
	#if (DSMDUR_MIL_GLB_SY > 0)
	DSM_bExtMILOnRequ = (MILLmp_VD_GetExtRequ() > 0);
	#endif
    #if (SY_PTO > 0)
    DSM_stPTO = PTOCtl_bEgd;                                /* DSM_GetPTOActv(void)                             */
    #endif
    #if ((IUMPR_SY > 0) && (HEVTYP_SY  > 0))
    DSM_stFuEngOp = 
    /* no platform implementation for hybrid projects possible  *
     * this function has to be implemented project specific      */
    #error >>>> 'HEVTYP_SY' >0 not supported!
    #endif
    #if ((IUMPR_SY > 0) && (DIUMPR_EVAPDEN_SY > 0) && (HEVCHGR_SY > 0))
    DSM_tiPrpSysOff = 
    /* no plattform implementation for hybrid projects possible  *
     * this function has to be implemented project specific      */
    #error >>>> 'HEVCHGR_SY' >0 not supported!
    #endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/*
 ***************************************************************************************************
 * Functions
 *
 * All input and output of the library functions is handled via function calls. This makes the
 * interface to the library independent of the configuration.
 * For each configuration all function calls must be filled with usefull contens on a project
 * specific branch.
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * This function returns a bit mask of the actual operation modes for the DFC enable mask.
 * This operation modes are used to suppress dfc handling during selected conditons.
 *
 * Contens of function project dependent.
 *
 * \return   Bitmask with operation modes
 *
 ***************************************************************************************************
 */
#if (DFC_DISBLMSKBYTES_SY < 4)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFC_GetEnModes(void)
{
    uint16 ret_val;

    /* Default value for mask, replace with real values: */
    ret_val = 0;

#if (DFC_CTLDISBLLAYOUT_SY == 0)

    /***********************************************************************************/
    /* bit 15 is used to handle unused DFCs, it is not necessary to set it here
    SrvB_SetBit(ret_val, DFC_DISBL_MSK_DFC_UNUSED_POS); */
    /***********************************************************************************/

#else

    /***********************************************************************************/
    /* bit 1 is used to handle unused DFCs, it is not necessary to set it here
    SrvB_SetBit(ret_val, DFC_DISBL_MSK_DFC_UNUSED_POS); */

    /* bit 0 is calibration flag for inhibit behaviour under disable condition
    and no disable condition so it MUST NOT be set here
    active clear of bit 0 costs runtime
    retVal &= 0xFFFE; */

 #if (DFC_DISBLMSKBYTES_SY > 1)
    /* bit 8 - 15 only available if size uint16 is configured for disable mask         */
 #endif
    /***********************************************************************************/

#endif
    /* copy value on measurement point */
    DSM_DisblMode_mp = ret_val;

    return((uint)ret_val);
    /* DS = Fade out mask operation mode */
    /* GS no previous function */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


/**
 ***************************************************************************************************
 * This function returns a bit mask of the actual operation modes for the DFC enable mask.
 * This operation modes are used to suppress dfc handling during selected conditons.
 *
 * Contens of function project dependent.
 *
 * \return   Bitmask with operation modes
 *
 ***************************************************************************************************
 */
 #if (DFC_DISBLMSKBYTES_SY == 4)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DFC_GetEnModes32(void)
{
    uint32 ret_val;

    /* Default value for mask, replace with real values: */
    ret_val = 0;


/* Implicitly, DFC_CTLDISBLLAYOUT_SY == 1; the case DFC_CTLDISBLLAYOUT_SY == 0 is not allowed in this 
    function. Scripts will generate a break.
    4 bytes size of DFC_DisblMsk2 are configured. */

    /***********************************************************************************/
    /* copy value on measurement point */
    DSM_DisblModeExt_mp = ret_val;

    return(ret_val);
    /* DS = Fade out mask operation mode */
    /* GS: no previous function */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

/**
 ***************************************************************************************************
 * This function returns the current ECU Identifier in a system with more than one ECU.
 * The Identifier is used to prevent error entries which does not belong to the selected ECU.
 *
 * Content of function project dependent.
 *
 * \return   actual ECU Identifier
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFC_GetECUId(void)
{
    uint8 ret_val;

    ret_val = DSM_ECUId ;

    return((uint)ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * This function returns the actual coolant temperature.
 *
 * \return   actual coolant temperature (coversion: Temp_Cels)
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
sint16 DSMAUX_GetTClnt(void)
{
    sint16 ret_val;

    /* copy coolant temperature */
    ret_val = DSM_tEngDS;

    return(ret_val);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function returns the actual ambient temperature.
 *
 * \return   actual ambient air temperature (coversion: Temp_Cels)
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
sint16 DSM_GetTEnv(void)
{
    sint16 ret_val;

    /* copy actual ambient air temperature */
    ret_val = DSM_tEnv;

    return(ret_val);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function returns the actual ambient air pressure temperature.
 *
 * \return   actual ambient air pressure (coversion: Pres_hPa)
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
sint16 DSM_GetPEnv(void)
{
    sint16 ret_val;

    /* copy actual ambient air pressure */
    ret_val = DSM_pEnv;

    return(ret_val);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function returns the actual vehicle speed.
 *
 * \return   actual actual vehicle speed (coversion: Vel)
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
sint16 DSM_GetVVeh(void)
{
    sint16 ret_val;

    /* copy actual vehicle speed */
    ret_val = DSM_vVeh;

    return(ret_val);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function returns the current accelerator pedal position.
 *
 * \return   current accelerator pedal position (coversion: Prc)
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
sint16 DSM_GetRAPP(void)
{
    sint16 ret_val;

    /* copy current accelerator pedal position */
    ret_val = DSM_rAPP;

    return(ret_val);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function returns the actual status of the wiggle test (dfes entry limit set by tester
 * to minimum value).
 *
 * Contens of function project dependent.
 *
 * \return   actual wiggle test status from tester
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetStWiggle(void)
{
    uint ret_val;
    /* Default value for wiggle test status, replace with real values: */
    ret_val = 0;

    /* copy value on measurement point */
    DSM_stWiggle_mp = (uint8)ret_val;

    return(ret_val);
    /* DS = ? */
    /* GS: no predecessor functionality */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 * This function returns the actual really active drive mode.
 *
 * Contens of function project dependent. Therefore the bit assignment must be documented
 * project specific. The return Value is shown on DSCHED_stDrvMode.
 *
 * This drive mode contains conditions which can not be influenced by the operation mode coordinator
 * (e.g. overrun, post drive, ...). This modes are normally given by the driver and the driving
 * situation. This modes are used for freeze of ramps during incompatible modes (otherwise
 * for rare modes like overrun the ramps would be always at the upper limit for scheduling) and
 * as a additional enable condition.
 *
 * \return   active drive mode mask
 *
 ***************************************************************************************************
 */
#if (CMBTYP_SY == CMBTYP_DS)
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSCHED_GetDrvMode(void)
{

    /* Default value for mask, replace with real values: */
    return(0xFFFF);


    /* default: return(0xFFFF); */


    /* GS: no predecessor functionality */
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
#endif






/**
 ***************************************************************************************************
 * This function returns the actual really active operation mode from the operation mode
 * coordinator.
 *
 * \return   active operation mode mask
 *
 ***************************************************************************************************
 */
#if (DSCHED_COEOM_SY != 0)
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSCHED_GetCoOpMode(void)
{
    uint ret_val;
	
    ret_val = DSM_stCoOpMode ; 
	
    return ret_val;

}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
#endif


/**
 ***************************************************************************************************
 * This function returns the possible operation modes from the operation mode
 * coordinator.
 *
 * \return   possible operation mode mask
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSCHED_GetCoPrmsOpMode(void)
{
    /* Value for GS standard configuration. */
    uint ret_val;
	
    ret_val = DSM_stCoPrmsOpMode;
	
    return ret_val;

}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function returns the operation mode which shall be used during a transition of operation
 * mode is taking place.
 *
 * \return   operation mode mask during transition
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSCHED_GetCoTransitionOpMode(void)
{
    /* Value for GS standard configuration. */
#if (GDI_SY != 0)
    return ((uint)DSMBDETRANS);
#else
    return (0xFFFF);
#endif
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function returns true if the operation mode is within a transition and therefore instable.
 *
 * \return   instable status
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSCHED_GetInstableStatus(void)
{
    /* Value for GS standard configuration. */
    bool ret_val;
	
    ret_val = DSM_bInstableStatus; 
	
    return (uint)ret_val;

}
__PRAGMA_USE__CODE__dsm__LowSpeed__END




/**
 ***************************************************************************************************
 * This function sets the operation mode demandes by the DSM, if operation mode coordinator is
 * present it is a dummy funciton only
 * entered.
 *
 * \param   demanded operation mode mask
 *
 ***************************************************************************************************
 */
#if (DSCHED_COEOM_SY != 0)
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DSCHED_SetOpModeDem(uint16 stModeDemand)
{
    /* Implementation for GS standard configuration. */
#if (GDI_SY != 0)
    DSM_stOpMDes = stModeDemand;
#else
    PARAM_UNUSED(stModeDemand);
#endif
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
#endif



/**
 ***************************************************************************************************
 * This function returns the "Ready for Driving" status.
 * In combustion engine systems this is when engine start is completed and engine is running.
 * In hybrid systems this is when electric power supply is ready in a way that electric engine and
 * hence the vehicle can be started immediately.
 *
 * \return   "Ready for Driving" status.
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSM_GetStStrtEnd(void)
{
    uint stRet;

    stRet = (uint)DSM_stStrEnd; 

    return(stRet);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END




/**
 ***************************************************************************************************
 * This function returns true function tester is active.
 *
 * \return   function tester status
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSCHED_GetStFuncTst(void)
{
    uint8 ret_val;
	
	ret_val = DSM_bStFuncTst;

    return ((uint)ret_val);

    /* default: return(0); */
    /* GS: return( GET_B_fa); */
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END



/**
 ***************************************************************************************************
 * This function sets the information that the function tester is used. If this variable is not
 * necessary it is a dummy function.
 *
 * \param   demanded operation mode mask
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DSCHED_SetStFuncTst(uint8 stFunctTst)
{
    /* Implementation for GS standard configuration. */
#if (GDI_SY != 0)
    DSM_bFuncTstActv = (bool)stFunctTst;
#else
    PARAM_UNUSED(stFunctTst)
#endif
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END





/**
 ***************************************************************************************************
 * This function delivers the actual external enable conditions.
 *
 * Contens of function project dependent.
 *
 * \param    none
 * \return   condition mask.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSMDur_GetExtRequ(void)
{
    return(0);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


/**
 ***************************************************************************************************
 * This function delivers the actual external reset conditions.
 *
 * Contens of function project dependent.
 *
 * \param    none
 * \return   condition mask.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSMDur_GetExtRstRequ(void)
{
    return(0);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END

/**
 ***************************************************************************************************
 * This function delivers the actual distance value from the system.
 * The return value must have a quantization of 1m / increment. This is necessary,
 * because counters for Mode01 are calculated based on this value.
 *
 * The return value must have a quantization of 1m / increment
 *
 * \param    none
 * \return   distance.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__LowSpeed__START
sint32 DSMDur_GetDist(void)
{
    sint32 ret_val;
    ret_val = DSM_lDst;
    return(ret_val);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END

/**
 ***************************************************************************************************
 * This function delivers the actual Engine On time value from the system.
 * As long as this information is not available
 * the function have to return a specific value (DSMDUR_CTR_INVLD).
 *
 * The return value must have a quantization of 1s / increment
 *
 * \param    none
 * \return   distance.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
sint32 DSMDur_GetTi(void)
{
    return((sint32)DSM_CoEngtiNormalOBD);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END

/**
 ***************************************************************************************************
 * This function delivers if there is an external ECU which currently activates the MIL
 * because of a MIL relevant error.
 * This information is used to calculate counters for all ECUs off the vehicle
 * e.g. the PID21h (driven distance with activated MIL)
 *
 * \param    none
 * \return   TRUE: external MIL requests exists, FALSE: otherwise
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if (DSMDUR_MIL_GLB_SY > 0)
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSMDur_GetExtMILOnRequ(void)
{
    bool ret = DSM_bExtMILOnRequ; //(MILLmp_VD_GetExtRequ() > 0);
    return (uint)ret;
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
#endif


/**
 ***************************************************************************************************
 * This function delivers the information about a programming event.
 * In DIUMPR this information is required to clear all ratios and the global counter.
 * The function is called by the DSM during the init process.
 * Pls. ensure that the information is already available at this time
 *
 * Contens of function project dependent.
 *
 * \param    none
 * \return   0 (programming event not detected) 1 (programming event detected)
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint DSM_GetPrgEvt(void)
{
    uint ret_val;

    ret_val = 0;

    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END



/**
 ***************************************************************************************************
 * This function delivers are unique identifier for the ECU program version.
 * It is used by DSM to detect a reprogramming / ECU flashing events, hence this value should only
 * change in those cases.
 *
 * \param    none
 * \return   unique program version identifier
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint64 DSM_GetPrgVersId(void)
{
    uint64 ret_val;

    ret_val = rba_MemLay_CompIdLast_u64;


    return ret_val;
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END


#if (DFES_PDTC_SY > 0)
/**
 ***************************************************************************************************
 * This function should be used to suppress PDTC only during the production
 * process. No disable condition used in this function should be active when the production
 * phase is completed. The function returns a 8-bit mask of all conditions
 * which are used to Disable the PDTC. The bit position is according to projects interest. The
 * measurement point DSM_PDTCDisbl_mp gives the active disable conditions
 *
 * Contents of function project dependent.
 *
 * \return   Bit mask of disable condition
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
uint8 DSM_PDTCDisbl(void)
{
    uint8 ret_val;

    /* Usually return value must be 0.
       A value greater than zero has to be returned only when special disable conditions has to
       be used during production phase to supress PDTC. These conditions must be deactivated
       at the end of the production phase!!! */
    ret_val = 0u;

    DSM_PDTCDisbl_mp = ret_val;

    return(ret_val);
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
#endif



#if (SY_PTO > 0)
/**
 ***************************************************************************************************
 * This function returns true if PTO conditions are met else returns false.
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__LowSpeed__START

bool DSM_GetPTOActv(void)
{

    bool ret_val;

    /* Initialization of return value*/
    ret_val = FALSE;


    /*condition to check power take off mode
     The message is project dependent*/
    if(DSM_stPTO  > 0)
    {
     /* return TRUE in case PTOCtl_bEgd is set */
        ret_val = TRUE;
    }


    return(ret_val);

}
__PRAGMA_USE__CODE__dsm__LowSpeed__END

#endif

/**
 ***************************************************************************************************
 * This function returns fueled engine operation status of hybrid vehicle
 *
 * Content of function project dependent. Implementation defines the inhibit configuration of
 * FId_DIUMPRGenDenom1, FId_DIUMPRIgnFuEng.
 *
 * \return   TRUE: if fueled engine operation is active
 *
 ***************************************************************************************************
 */
#if ((IUMPR_SY > 0) && (HEVTYP_SY  > 0))
__PRAGMA_USE__CODE__dsm__LowSpeed__START
bool DSM_GetFuEngOp(void)
{
    bool ret_val;

    ret_val = DSM_stFuEngOp;

    /* no plattform implementation for hybrid projects possible  *
     * this function has to be implemented project specific      */
    #error >>>> 'HEVTYP_SY' >0 not supported!

    return(ret_val);

    /* DS =  */
    /* GS =  */
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
#endif

/**
 ***************************************************************************************************
 * This function returns the continuous time of inactive propulsion system of plug-in hybrid vehicle
 *
 * Content of function project dependent. Implementation defines the inhibit configuration of
 * FId_DIUMPREvapMonTiPrpSysOff.
 *
 * \return   inactive time of propulsion system (must include the ECU off time)
 *           (coversion: Time_s)
 *
 ***************************************************************************************************
 */
#if ((IUMPR_SY > 0) && (DIUMPR_EVAPDEN_SY > 0) && (HEVCHGR_SY > 0))
__PRAGMA_USE__CODE__dsm__LowSpeed__START
bool DSM_GetTiPrpSysOff(sint32 *tiPrpSysOff)
{
    bool valid;

    valid =
    
    /* no plattform implementation for hybrid projects possible  *
     * this function has to be implemented project specific      */
    #error >>>> 'HEVCHGR_SY' >0 not supported!

    /* copy value on measurement point */
    DSM_stTiPrpSysOff_mp = valid;

    *tiPrpSysOff = DSM_tiPrpSysOff;


    return(valid);

    /* DS =  */
    /* GS =  */
}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
#endif
