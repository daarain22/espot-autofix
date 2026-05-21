/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTCY327_INL_H
#define RBA_IOEXTCY327_INL_H


#include "rba_IoExtCy327.h"

#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtCy327_Prv.h"
#include "rba_IoExtCy327_Cfg_SchM.h"


//--------------------------------------------------------------------------------------------------------------------
// Begin of power supply interfaces (for rba_IoSigPwr)
//--------------------------------------------------------------------------------------------------------------------

// low-level bit access functions (get register content)
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Bo_En(boolean *isActive_b)
{
    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_VREG ,RBA_IOEXTCY327_VREG_BOEN_MSK );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_BOOST_FN_DISABLED)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}


/* Bit Access API to read the status of BO_ON flag of the VREG register. */
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Bo_On(boolean *isActive_b)
{
    Std_ReturnType retval_uo = E_NOT_OK;

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_VREG ,RBA_IOEXTCY327_VREG_BOON_MSK );

    /* Check for communication failure. If not, provide status of the bit */
    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_BOOST_ON_FLAG_CLEARED)
        {
            /* flag is set */
            *isActive_b = TRUE;
        }
        else
        {
            /* flag is cleared */
            *isActive_b = FALSE;
        }
        retval_uo = E_OK;
    }
    return(retval_uo);
}


LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Boost_TLim(boolean *isActive_b)
{
    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_VREG ,RBA_IOEXTCY327_VREG_BOOSTTLIM_MSK );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_TIME_LIMIT_FN_DISABLED)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}


LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Can_Wak_En(boolean *isActive_b)
{
    uint8 stSignal_pu8 =    rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_WAK_CAN ,
                                                     RBA_IOEXTCY327_WAKCAN_RCANWAKEN_MSK    ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_RCANWAKEN_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Fin_Wak(boolean *isActive_b)
{

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STATUS ,RBA_IOEXTCY327_STAT_FINWAK_MSK  ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_BIT_NO_EFFECT)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Wda(boolean *isActive_b)
{

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STATUS ,RBA_IOEXTCY327_STAT_WDA_MSK ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != 0x00)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

/***********************************************************************************/
/**rba_IoExtCy327_Get_Wda API provide the Active state of WDA line                **/
/**i.e. if WDA line is low, active state would High and vice versa                **/
/***********************************************************************************/
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_Wda(boolean *isActive_b)
{

    uint8 stSignal_pu8 =     rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STATUS ,RBA_IOEXTCY327_STAT_WDA_MSK ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != 0x00)
        {
            *isActive_b = FALSE;
        }
        else
        {
            *isActive_b = TRUE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Fin_Wak_E(boolean *isActive_b)
{

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STATUS ,RBA_IOEXTCY327_STAT_FINWAKE_MSK  );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != 0x00)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Init_Wdr(boolean *isActive_b)
{

    uint8 stSignal_pu8 =   rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_INIT ,RBA_IOEXTCY327_INIT_WDR_MSK    ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != 0x00)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}


LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Can_Tdi(boolean *isActive_b)
{

    uint8 stSignal_pu8 =   rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_INIT ,RBA_IOEXTCY327_INIT_CANTDI_MSK ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != 0x00)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Tst0(boolean *isActive_b)
{

  uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_AB1_LOCK , RBA_IOEXTCY327_AB1LOCK_TST0_MSK );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != 0x00)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Tst1(boolean *isActive_b)
{

  uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_AB1_LOCK , RBA_IOEXTCY327_AB1LOCK_TST1_MSK );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != 0x00)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}


LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Nl(boolean *isActive_b)
{

    uint8 stSignal_pu8 =  ((rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STATUS ,RBA_IOEXTCY327_STAT_NL_MSK ) ));

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != 0x00)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_NlRst(boolean *isActive_b)
{

    uint8 stSignal_pu8 =  rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_INIT ,RBA_IOEXTCY327_INIT_NLRST_MSK  )  ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_T15RST_RST_SRC)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}


LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Pf_U_Sup(boolean *isActive_b)
{

  uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STC_CON ,RBA_IOEXTCY327_STCCON_RPFUSUP_MSK );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_BIT_NO_EFFECT)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_SetMr(boolean *isActive_b)
{

    uint8 stSignal_pu8 =    rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_MR ,RBA_IOEXTCY327_MR_RSETMR_MSK   ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_MR_OFF)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

/*************************************************************************************
 * If DET errors are configured, and if the WAKi latched information is accessed
 * through DIO API, this API returns a E_NOT_OK. If not, the API always returns
 * E_OK with a status based on the latched variable information.
  *************************************************************************************/
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak1_Event(boolean *isActive_b)
{
    Std_ReturnType retval_uo;
#if (RBA_IOEXTCY327_DIO_CFG_API == STD_ON)
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    if(rba_IoExtCy327_stDioApiOn_b == TRUE)
    {
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_DIOWAK_GETAPI,
                         RBA_IOEXTCY327_E_DIO_API_IN_USE );
        retval_uo = E_NOT_OK;
    }
    else
#endif
#endif
    {
        if (rba_IoExtCy327_wak1_u8 == RBA_IOEXTCY327_WAK_SET)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        retval_uo = E_OK;
    }
    return(retval_uo);
}

/*************************************************************************************
 * If DET errors are configured, and if the WAKi latched information is accessed
 * through DIO API, this API returns a E_NOT_OK. If not, the API always returns
 * E_OK with a status based on the latched variable information.
  *************************************************************************************/

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak2_Event(boolean *isActive_b)
{
    Std_ReturnType retval_uo;
#if (RBA_IOEXTCY327_DIO_CFG_API == STD_ON)
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    if(rba_IoExtCy327_stDioApiOn_b == TRUE)
    {
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_DIOWAK_GETAPI,
                         RBA_IOEXTCY327_E_DIO_API_IN_USE );
        retval_uo = E_NOT_OK;
    }
    else
#endif
#endif
    {
        if (rba_IoExtCy327_wak2_u8 == RBA_IOEXTCY327_WAK_SET)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        retval_uo = E_OK;
    }
    return(retval_uo);
}

/*************************************************************************************
 * If DET errors are configured, and if the WAKi latched information is accessed
 * through DIO API, this API returns a E_NOT_OK. If not, the API always returns
 * E_OK with a status based on the latched variable information.
  *************************************************************************************/
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak3_Event(boolean *isActive_b)
{
    Std_ReturnType retval_uo;

#if (RBA_IOEXTCY327_DIO_CFG_API == STD_ON)
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    if(rba_IoExtCy327_stDioApiOn_b == TRUE)
    {
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_DIOWAK_GETAPI,
                         RBA_IOEXTCY327_E_DIO_API_IN_USE );
        retval_uo = E_NOT_OK;
    }
    else
#endif
#endif
    {
        if (rba_IoExtCy327_wak3_u8 == RBA_IOEXTCY327_WAK_SET)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        retval_uo = E_OK;
    }
    return(retval_uo);
}


LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Can(boolean *isActive_b)
{

  uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_WAK_CAN ,RBA_IOEXTCY327_WAKCAN_RCANWAK_MSK );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_RCANWAK_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Pin1(boolean *isActive_b)
{

   uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet(   RBA_IOEXTCY327_RP_IDX_RD_WAK ,RBA_IOEXTCY327_WAK_RWAKPIN1_MSK )  ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_RWAKPIN1_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Pin2(boolean *isActive_b)
{

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet(   RBA_IOEXTCY327_RP_IDX_RD_WAK ,RBA_IOEXTCY327_WAK_RWAKPIN2_MSK ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_RWAKPIN2_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Pin3(boolean *isActive_b)
{

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_WAK ,RBA_IOEXTCY327_WAK_RWAKPIN3_MSK ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_RWAKPIN3_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Stc(boolean *isActive_b)
{

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_WAK ,RBA_IOEXTCY327_WAK_RWAKSTC_MSK ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_RWAKSTC_LOW)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_PsOff(boolean *isActive_b)
{

   uint8 stSignal_pu8 = ((rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STATUS ,RBA_IOEXTCY327_STAT_PSOFF_MSK )));

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_PSOFF_LOW)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_St(boolean *isActive_b)
{

    uint8 stSignal_pu8 =    rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STATUS ,RBA_IOEXTCY327_STAT_ST_MSK  );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_ST_LOW )
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Vpr_Conf(boolean *isActive_b)
{

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_VREG, RBA_IOEXTCY327_VREG_VPRCONF_MSK );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_VPR_NORMAL_MODE)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Wak_Pin1(boolean *isActive_b)
{

    uint8 stSignal_pu8 =  rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_WAK ,RBA_IOEXTCY327_WAK_WAKPIN1_MSK ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_WAKPIN1_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Wak_Pin2(boolean *isActive_b)
{

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_WAK ,RBA_IOEXTCY327_WAK_WAKPIN2_MSK ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_WAKPIN2_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}


LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Wak_Pin3(boolean *isActive_b)
{

    uint8 stSignal_pu8 =    rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_WAK ,RBA_IOEXTCY327_WAK_WAKPIN3_MSK ) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_WAKPIN3_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

/*************************************************************************************
 * If DET errors are configured, and if the WAKi latched information is accessed
 * through DIO API, this API returns a E_NOT_OK. If not, the API always returns
 * E_OK after clearing the latched variable information.
  *************************************************************************************/

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_R_Wak1_Event(boolean isActive_b)
{
    Std_ReturnType retval_uo;
#if (RBA_IOEXTCY327_DIO_CFG_API == STD_ON)
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    if(rba_IoExtCy327_stDioApiOn_b == TRUE)
    {
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_DIOWAK_SETAPI,
                         RBA_IOEXTCY327_E_DIO_API_IN_USE );
        retval_uo = E_NOT_OK;
    }
    else
#endif
#endif
    {
        if( isActive_b == FALSE)
        {

            rba_IoExtCy327_wak1_u8 = 0;

            retval_uo = E_OK;
        }
        else
        {
            retval_uo = E_NOT_OK;
        }
    }
    return(retval_uo);
}

/*************************************************************************************
 * If DET errors are configured, and if the WAKi latched information is accessed
 * through DIO API, this API returns a E_NOT_OK. If not, the API always returns
 * E_OK after clearing the latched variable information.
  *************************************************************************************/
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_R_Wak2_Event(boolean isActive_b)
{
    Std_ReturnType retval_uo;
#if (RBA_IOEXTCY327_DIO_CFG_API == STD_ON)
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    if(rba_IoExtCy327_stDioApiOn_b == TRUE)
    {
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_DIOWAK_SETAPI,
                         RBA_IOEXTCY327_E_DIO_API_IN_USE );
        retval_uo = E_NOT_OK;
    }
    else
#endif
#endif
    {
        if( isActive_b == FALSE)
        {

            rba_IoExtCy327_wak2_u8 = 0;

            retval_uo = E_OK;
        }
        else
        {
            retval_uo = E_NOT_OK;
        }
    }
    return(retval_uo);
}

/*************************************************************************************
 * If DET errors are configured, and if the WAKi latched information is accessed
 * through DIO API, this API returns a E_NOT_OK. If not, the API always returns
 * E_OK after clearing the latched variable information.
  *************************************************************************************/
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_R_Wak3_Event(boolean isActive_b)
{
    Std_ReturnType retval_uo;
#if (RBA_IOEXTCY327_DIO_CFG_API == STD_ON)
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    if(rba_IoExtCy327_stDioApiOn_b == TRUE)
    {
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_DIOWAK_SETAPI,
                         RBA_IOEXTCY327_E_DIO_API_IN_USE );
        retval_uo = E_NOT_OK;
    }
    else
#endif
#endif
    {
        if( isActive_b == FALSE)
        {

            rba_IoExtCy327_wak3_u8 = 0;

            retval_uo = E_OK;
        }
        else
        {
            retval_uo = E_NOT_OK;
        }
    }
    return(retval_uo);
}

// low-level bit access functions (set register content)
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Bo_En(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
      rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_VREG, RBA_IOEXTCY327_VREG_BOEN_MSK,
                               RBA_IOEXTCY327_VREG_BOEN_MSK );
    }
    else
    {
        rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_VREG, RBA_IOEXTCY327_VREG_BOEN_MSK, 0 );
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Boost_TLim(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_VREG, RBA_IOEXTCY327_VREG_BOOSTTLIM_MSK,
                                 RBA_IOEXTCY327_VREG_BOOSTTLIM_MSK );
    }
    else
    {
        rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_VREG, RBA_IOEXTCY327_VREG_BOOSTTLIM_MSK, 0 );
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Can_Wak_En(boolean isActive_b)
{
    Std_ReturnType         retVal = E_NOT_OK;
    const rba_IoExtCy327_DeviceConfig_tst* const Device_cacst   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst;
    boolean isCanWakeUpSetAllowed_b     = Device_cacst->isCanWakeUpSetAllowed_b;

    /* If the tag rba_IoExtCy327_AllowCanWakupSetting is TRUE only then the CAN WAKEUP mode can be set */
	if(isCanWakeUpSetAllowed_b != FALSE)
    {
        if(isActive_b != FALSE)
        {
            rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN, RBA_IOEXTCY327_WAKCAN_SCANWAKEN_MSK|
                                     RBA_IOEXTCY327_WAKCAN_CCANWAKEN_MSK, RBA_IOEXTCY327_WAKCAN_SCANWAKEN_MSK );
        }
        else
        {
            rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN, RBA_IOEXTCY327_WAKCAN_SCANWAKEN_MSK|
                                     RBA_IOEXTCY327_WAKCAN_CCANWAKEN_MSK, RBA_IOEXTCY327_WAKCAN_CCANWAKEN_MSK )   ;
        }
        retVal = E_OK;
    }
    return retVal;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Fin_Wak(boolean isActive_b)
{
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    /* Abstract API is in use, This Bit access API should not be used */
    if(rba_IoExtCy327_isAbstractPwrApiInUse_b == TRUE)
    {
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_ABSAPI,
                             RBA_IOEXTCY327_E_ABS_API_IN_USE );
    }
#endif

    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_FINWAK_MSK,
                                  RBA_IOEXTCY327_STAT_FINWAK_MSK );
    }
    else
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_FINWAK_MSK,   0  )   ;
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Fin_Wak_E(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_FINWAKE_MSK,
                                  RBA_IOEXTCY327_STAT_FINWAKE_MSK );
    }
    else
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_FINWAKE_MSK,  0     );
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Init_Wdr(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSetInitReg ( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_WDR_MSK,
                                  RBA_IOEXTCY327_INIT_WDR_MSK );
    }
    else
    {
        rba_IoExtCy327_PowerSetInitReg ( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_WDR_MSK, 0 );
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Can_Tdi(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSetInitReg ( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_CANTDI_MSK,
                                  RBA_IOEXTCY327_INIT_CANTDI_MSK );
    }
    else
    {
        rba_IoExtCy327_PowerSetInitReg ( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_CANTDI_MSK, 0 )   ;
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Tst0(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_AB1_LOCK, RBA_IOEXTCY327_AB1LOCK_TST0_MSK,
                                  RBA_IOEXTCY327_AB1LOCK_TST0_MSK );
    }
    else
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_AB1_LOCK, RBA_IOEXTCY327_AB1LOCK_TST0_MSK, 0 )   ;
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Tst1(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_AB1_LOCK, RBA_IOEXTCY327_AB1LOCK_TST1_MSK,
                                  RBA_IOEXTCY327_AB1LOCK_TST1_MSK );
    }
    else
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_AB1_LOCK, RBA_IOEXTCY327_AB1LOCK_TST1_MSK, 0 )   ;
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Nl(boolean isActive_b)
{

#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    /* Abstract API is in use, This Bit access API should not be used */
    if(rba_IoExtCy327_isAbstractPwrApiInUse_b == TRUE)
    {
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_ABSAPI,
                             RBA_IOEXTCY327_E_ABS_API_IN_USE );
    }
#endif

    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_NL_MSK,
                                  RBA_IOEXTCY327_STAT_NL_MSK  );
    }
    else
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_NL_MSK,       0  );
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_NlRst(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSetInitReg( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_NLRST_MSK,
                                 RBA_IOEXTCY327_INIT_NLRST_MSK    );
    }
    else
    {
        rba_IoExtCy327_PowerSetInitReg( RBA_IOEXTCY327_PSIR_IDX_WR_INIT, RBA_IOEXTCY327_INIT_NLRST_MSK,  0   );
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Pf_U_Sup(boolean isActive_b)
{

    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_STCRegSet ( RBA_IOEXTCY327_SRS_IDX_WR_STC_CON, RBA_IOEXTCY327_STCCON_CRPFUSUP_MSK, 0 );
    }
    else
    {
        rba_IoExtCy327_STCRegSet ( RBA_IOEXTCY327_SRS_IDX_WR_STC_CON, RBA_IOEXTCY327_STCCON_CRPFUSUP_MSK,
                                  RBA_IOEXTCY327_STCCON_CRPFUSUP_MSK );
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_PsOff(boolean isActive_b)
{

#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    /* Abstract API is in use, This Bit access API should not be used */
    if(rba_IoExtCy327_isAbstractPwrApiInUse_b == TRUE)
    {
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_ABSAPI,
                             RBA_IOEXTCY327_E_ABS_API_IN_USE );
    }
#endif

    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_PSOFF_MSK,
                                  RBA_IOEXTCY327_STAT_PSOFF_MSK   );
    }
    else
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_STATUS ,RBA_IOEXTCY327_STAT_PSOFF_MSK,    0 );
    }
    return E_OK;
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Vpr_Conf(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_VREG, RBA_IOEXTCY327_VREG_VPRCONF_MSK,
                                  RBA_IOEXTCY327_VREG_VPRCONF_MSK );
    }
    else
    {
        rba_IoExtCy327_PowerSet ( RBA_IOEXTCY327_WP_IDX_WR_VREG, RBA_IOEXTCY327_VREG_VPRCONF_MSK, 0 );
    }
    return E_OK;
}

//-------------------------------------------------------------------------------------------------------------
// Begin of CanTrcv interfaces.
//-------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CanStby(boolean *isActive_b)
{

  uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_WAK_CAN ,RBA_IOEXTCY327_WAKCAN_CANSTBY_MSK );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_CANSTBY_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Can_Wak_Cond(boolean *isActive_b)
{

    uint8 stSignal_pu8 = rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_WAK_CAN ,
                                                  RBA_IOEXTCY327_WAKCAN_RCANWAKCOND_MSK) ;

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_CAN_WAKUP_COND_LO)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Set_CanStby(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN, RBA_IOEXTCY327_WAKCAN_CANSTBY_MSK,
                                 RBA_IOEXTCY327_WAKCAN_CANSTBY_MSK ) ;
    }
    else
    {
        rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN, RBA_IOEXTCY327_WAKCAN_CANSTBY_MSK,  0  ) ;
    }
    return E_OK;
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Can_Wak_Cond(boolean isActive_b)
{
    Std_ReturnType         retVal = E_NOT_OK;
    const rba_IoExtCy327_DeviceConfig_tst* const Device_cacst   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst;
    boolean isCanWakeUpSetAllowed_b     = Device_cacst->isCanWakeUpSetAllowed_b;

    /* If the tag rba_IoExtCy327_AllowCanWakupSetting is TRUE only then the CAN WAKEUP mode can be set */
    if(isCanWakeUpSetAllowed_b != FALSE)
    {
        if(isActive_b != FALSE)
        {
            rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN, RBA_IOEXTCY327_WAKCAN_SCANWAKCOND_MSK|
                                     RBA_IOEXTCY327_WAKCAN_CCANWAKCOND_MSK, RBA_IOEXTCY327_WAKCAN_SCANWAKCOND_MSK );
        }
        else
        {
            rba_IoExtCy327_PowerSet( RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN, RBA_IOEXTCY327_WAKCAN_SCANWAKCOND_MSK|
                                     RBA_IOEXTCY327_WAKCAN_CCANWAKCOND_MSK, RBA_IOEXTCY327_WAKCAN_CCANWAKCOND_MSK );
        }
        retVal = E_OK;
    }
    return retVal;
}
// The CanTrcv interfaces.

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CH_SCB(boolean *isActive_b)
{

    uint8 stSignal_pu8 = ( rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG,
                                                    RBA_IOEXTCY327_CANDIAG_CHSCB_MSK  ) );


    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 == RBA_IOEXTCY327_SCB_C_H)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }

}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CL_SCB(boolean *isActive_b)
{
    uint8 stSignal_pu8 = ( rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG,
                                                    RBA_IOEXTCY327_CANDIAG_CLSCB_MSK  ));
    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 == RBA_IOEXTCY327_SCB_C_L)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CH_SCG(boolean *isActive_b)
{

    uint8 stSignal_pu8 = ( rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG,
                                                    RBA_IOEXTCY327_CANDIAG_CHSCG_MSK  ) );
    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
       if(stSignal_pu8 == RBA_IOEXTCY327_SCG_C_H)
       {
           *isActive_b = TRUE;
       }
       else
       {
           *isActive_b = FALSE;
       }
       return E_OK;
    }
    else
    {
       return E_NOT_OK;
    }
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CL_SCG(boolean *isActive_b)
{

    uint8 stSignal_pu8 =  (  rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG,
                                                      RBA_IOEXTCY327_CANDIAG_CLSCG_MSK  ) );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
       if(stSignal_pu8 == RBA_IOEXTCY327_SCG_C_L)
       {
           *isActive_b = TRUE;
       }
       else
       {
           *isActive_b = FALSE;
       }
       return E_OK;
    }
    else
    {
       return E_NOT_OK;
    }
}

LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CH_SVdd(boolean *isActive_b)
{

    uint8 stSignal_pu8 =  (  rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG,
                                                      RBA_IOEXTCY327_CANDIAG_CHSVDD_MSK ) );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 == RBA_IOEXTCY327_SCVDD5_C_H)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CL_SVdd(boolean *isActive_b)
{

    uint8 stSignal_pu8 =  (  rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG,
                                                      RBA_IOEXTCY327_CANDIAG_CLSVDD_MSK ) );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 == RBA_IOEXTCY327_SCVDD5_C_L)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_Can_TOut(boolean *isActive_b)
{

    uint8 stSignal_pu8 = (  rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG,
                                                     RBA_IOEXTCY327_CANDIAG_CANTOUT_MSK) );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 == RBA_IOEXTCY327_CAN_DOM_TIME_OUT)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}


// The Stop Counter interfaces.
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Set_StcEn(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_STCRegSet ( RBA_IOEXTCY327_SRS_IDX_WR_STC_CON, RBA_IOEXTCY327_STCCON_CRSTCEN|
                                  RBA_IOEXTCY327_STCCON_SRSTCEN,  RBA_IOEXTCY327_STCCON_SRSTCEN ) ;
    }
    else
    {
        rba_IoExtCy327_STCRegSet ( RBA_IOEXTCY327_SRS_IDX_WR_STC_CON, RBA_IOEXTCY327_STCCON_CRSTCEN|
                                  RBA_IOEXTCY327_STCCON_SRSTCEN,  RBA_IOEXTCY327_STCCON_CRSTCEN ) ;
    }
    return E_OK;
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Set_StcMode(boolean isActive_b)
{
    if(isActive_b != FALSE)
    {
        rba_IoExtCy327_STCRegSet ( RBA_IOEXTCY327_SRS_IDX_WR_STC_CON, RBA_IOEXTCY327_STCCON_CRSTCMODE|
                                  RBA_IOEXTCY327_STCCON_SRSTCMODE, RBA_IOEXTCY327_STCCON_SRSTCMODE  ) ;
    }
    else
    {
        rba_IoExtCy327_STCRegSet ( RBA_IOEXTCY327_SRS_IDX_WR_STC_CON, RBA_IOEXTCY327_STCCON_CRSTCMODE|
                                  RBA_IOEXTCY327_STCCON_SRSTCMODE, RBA_IOEXTCY327_STCCON_CRSTCMODE ) ;
    }
    return E_OK;
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_StcEn(boolean *isActive_b)
{

    uint8 stSignal_pu8 = (  rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STC_CON,
                                                     RBA_IOEXTCY327_STCCON_RSTCEN_MSK ) );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_BIT_NO_EFFECT)
        {
            *isActive_b = FALSE;
        }
        else
        {
            *isActive_b = TRUE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_StcMode(boolean *isActive_b)
{

    uint8 stSignal_pu8 = (  rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_STC_CON,
                                                     RBA_IOEXTCY327_STCCON_RSTCMODE_MSK) );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_RSTC_MODE_BIT_LOW)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_StcUF(boolean *isActive_b)
{

    uint8 stSignal_pu8 = (  rba_IoExtCy327_PowerGet( RBA_IOEXTCY327_RP_IDX_RD_REGOV,
                                                     RBA_IOEXTCY327_REGOV_STCUF_MSK ) );

    if(stSignal_pu8 != RBA_IOEXTCY327_PRV_COM_ERR)
    {
        if(stSignal_pu8 != RBA_IOEXTCY327_STC_NOT_UNDERFLOW_STATE)
        {
            *isActive_b = TRUE;
        }
        else
        {
            *isActive_b = FALSE;
        }
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }
}

LOCAL_INLINE void rba_IoExtCy327_Delay(uint8 TimInUs)
{
      uint32 difftime_u32 = MCU_RB_US_TO_TIM0TICKS(TimInUs);
      uint32 Currtime_u32 = Mcu_Rb_GetSysTicks();
      uint32 prevtime_u32 = Mcu_Rb_GetSysTicks();


      while((Currtime_u32 - prevtime_u32)>difftime_u32)
      {
          Currtime_u32 = Mcu_Rb_GetSysTicks();
      }
}

#endif /** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) ***/
#endif /** End of -- #ifndef ***/




