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

#ifndef _SRVB_CONTROL_INL_H
#define _SRVB_CONTROL_INL_H

/**
 ***********************************************************************************************************************
 * srvb_control_inl.h
 * Service Library Header (Inline) with CONTROL FUNCTIONS
 *
 * Implementation of CONTROL FUNCTIONS with 32-Bit inputs and 32-Bit output.
 * You can detect edges, make a hysteresis, have a flip-flop and have counters here.
 *
 ***********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 *
 * List of functions:
 *
 * SrvB_CounterU8Set,        SrvB_CounterU16Set,        SrvB_CounterU32Set
 *
 **********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 *
 *
 *
 * CONTROL COUNTER
 *
 *
 *
 ***********************************************************************************************************************
 */


/**
 ***************************************************************************************************
 * SrvB_CounterU8Set
 *
 * \brief Set service for uint8 counter.
 *
 * detailed description:
 * Sets or resets the internal counter value of uint8 counter service
 *
 * \param   uint8* const Counter_cpu8    Pointer to counter value
 * \param   uint8 Val_u8                 Value to be set
 * \return  void
 ***************************************************************************************************
 */
LOCAL_INLINE void SrvB_CounterU8Set_inline(uint8* const Counter_cpu8, uint8 Val_u8)
{
    *Counter_cpu8 = Val_u8;
}


/**
 ***************************************************************************************************
 * SrvB_CounterU16Set
 *
 * \brief Set service for uint16 counter.
 *
 * detailed description:
 * Sets or resets the internal counter value of uint16 counter service
 *
 * \param   uint16* const Counter_cpu16    Pointer to counter value
 * \param   uint16 Val_u16                 Value to be set
 * \return  void
 ***************************************************************************************************
 */
LOCAL_INLINE void SrvB_CounterU16Set_inline(uint16* const Counter_cpu16, uint16 Val_u16)
{
    *Counter_cpu16 = Val_u16;
}


/**
 ***************************************************************************************************
 * SrvB_CounterU32Set
 *
 * \brief Set service for uint32 counter.
 *
 * detailed description:
 * Sets or resets the internal counter value of uint32 counter service
 *
 * \param   uint32* const Counter_cpu32    Pointer to counter value
 * \param   uint32 Val_u32                 Value to be set
 * \return  void
 ***************************************************************************************************
 */
LOCAL_INLINE void SrvB_CounterU32Set_inline(uint32* const Counter_cpu32, uint32 Val_u32)
{
    *Counter_cpu32 = Val_u32;
}

LOCAL_INLINE bool SrvB_SwitchHystLRE_U32_B_inline(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb)
{
    if(X_u32 >= Rsp_u32)
    {
        *State_pb = TRUE;
    }
    else
    {
        if (X_u32 < Lsp_u32)
        {
            *State_pb = FALSE;
        }
        /* No else: The state is not modified */
    }

    return *State_pb;
}

LOCAL_INLINE bool SrvB_SwitchHystLER_U32_B_inline(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb)
{
    if(X_u32 > Rsp_u32)
    {
        *State_pb = TRUE;
    }
    else
    {
        if (X_u32 <= Lsp_u32)
        {
            *State_pb = FALSE;
        }
        /* No else: The state is not modified */
    }

    return *State_pb;
}

LOCAL_INLINE bool SrvB_SwitchHystLREI_U32_B_inline(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb)
{
    if(X_u32 >= Rsp_u32)
    {
        *State_pb = FALSE;
    }
    else
    {
        if (X_u32 < Lsp_u32)
        {
            *State_pb = TRUE;
        }
        /* No else: The state is not modified */
    }

    return *State_pb;
}

LOCAL_INLINE bool SrvB_SwitchHystLERI_U32_B_inline(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb)
{
    if(X_u32 > Rsp_u32)
    {
        *State_pb = FALSE;
    }
    else
    {
        if (X_u32 <= Lsp_u32)
        {
            *State_pb = TRUE;
        }
        /* No else: The state is not modified */
    }

    return *State_pb;
}


LOCAL_INLINE bool SrvB_SwitchHystLED_U32_B_inline(uint32 X_u32, uint32 Lsp_u32, uint32 Delta_u32, bool * State_pb)
{
    uint32 Rsp_u32;
    
    
    Rsp_u32 = SrvB_Add_U32U32_U32_inline(Lsp_u32, Delta_u32);
    
    return(SrvB_SwitchHystLERI_U32_B_inline(X_u32, Lsp_u32, Rsp_u32, State_pb));
}


LOCAL_INLINE bool SrvB_SwitchHystLDE_U32_B_inline(uint32 X_u32, uint32 Lsp_u32, uint32 Delta_u32, bool * State_pb)
{
    uint32 Rsp_u32;
    
    
    Rsp_u32 = SrvB_Add_U32U32_U32_inline(Lsp_u32, Delta_u32);
    
    return(SrvB_SwitchHystLREI_U32_B_inline(X_u32, Lsp_u32, Rsp_u32, State_pb));
}


LOCAL_INLINE bool SrvB_SwitchHystDER_U32_B_inline(uint32 X_u32, uint32 Delta_u32, uint32 Rsp_u32, bool * State_pb)
{
    uint32 Lsp_u32;

    
    Lsp_u32 = SrvB_Sub_U32U32_U32_inline(Rsp_u32, Delta_u32);

    return(SrvB_SwitchHystLER_U32_B_inline(X_u32, Lsp_u32, Rsp_u32, State_pb));
}

LOCAL_INLINE bool SrvB_SwitchHystDRE_U32_B_inline(uint32 X_u32, uint32 Delta_u32, uint32 Rsp_u32, bool * State_pb)
{
    uint32 Lsp_u32;

    
    Lsp_u32 = SrvB_Sub_U32U32_U32_inline(Rsp_u32, Delta_u32);

    return(SrvB_SwitchHystLRE_U32_B_inline(X_u32, Lsp_u32, Rsp_u32, State_pb));
}

LOCAL_INLINE bool SrvB_SwitchHystLRE_S32_B_inline(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb)
{
    if(X_s32 >= Rsp_s32)
    {
        *State_pb = TRUE;
    }
    else
    {
        if (X_s32 < Lsp_s32)
        {
            *State_pb = FALSE;
        }
        /* No else: The state is not modified */
    }

    return *State_pb;
}

LOCAL_INLINE bool SrvB_SwitchHystLER_S32_B_inline(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb)
{
    if(X_s32 > Rsp_s32)
    {
        *State_pb = TRUE;
    }
    else
    {
        if (X_s32 <= Lsp_s32)
        {
            *State_pb = FALSE;
        }
        /* No else: The state is not modified */
    }

    return *State_pb;
}

LOCAL_INLINE bool SrvB_SwitchHystLREI_S32_B_inline(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb)
{
    if(X_s32 >= Rsp_s32)
    {
        *State_pb = FALSE;
    }
    else
    {
        if (X_s32 < Lsp_s32)
        {
            *State_pb = TRUE;
        }
        /* No else: The state is not modified */
    }

    return *State_pb;
}

LOCAL_INLINE bool SrvB_SwitchHystLERI_S32_B_inline(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb)
{
    if(X_s32 > Rsp_s32)
    {
        *State_pb = FALSE;
    }
    else
    {
        if (X_s32 <= Lsp_s32)
        {
            *State_pb = TRUE;
        }
        /* No else: The state is not modified */
    }

    return *State_pb;
}


LOCAL_INLINE bool SrvB_SwitchHystLED_S32_B_inline(sint32 X_s32, sint32 Lsp_s32, sint32 Delta_s32, bool * State_pb)
{
    sint32 Rsp_s32;
    
    
    Rsp_s32 = SrvB_Add_S32S32_S32_inline(Lsp_s32, Delta_s32);
    
    return(SrvB_SwitchHystLERI_S32_B_inline(X_s32, Lsp_s32, Rsp_s32, State_pb));
}


LOCAL_INLINE bool SrvB_SwitchHystLDE_S32_B_inline(sint32 X_s32, sint32 Lsp_s32, sint32 Delta_s32, bool * State_pb)
{
    sint32 Rsp_s32;
    
    
    Rsp_s32 = SrvB_Add_S32S32_S32_inline(Lsp_s32, Delta_s32);
    
    return(SrvB_SwitchHystLREI_S32_B_inline(X_s32, Lsp_s32, Rsp_s32, State_pb));
}


LOCAL_INLINE bool SrvB_SwitchHystDER_S32_B_inline(sint32 X_s32, sint32 Delta_s32, sint32 Rsp_s32, bool * State_pb)
{
    sint32 Lsp_s32;

    
    Lsp_s32 = SrvB_Sub_S32S32_S32_inline(Rsp_s32, Delta_s32);

    return(SrvB_SwitchHystLER_S32_B_inline(X_s32, Lsp_s32, Rsp_s32, State_pb));
}

LOCAL_INLINE bool SrvB_SwitchHystDRE_S32_B_inline(sint32 X_s32, sint32 Delta_s32, sint32 Rsp_s32, bool * State_pb)
{
    sint32 Lsp_s32;

    
    Lsp_s32 = SrvB_Sub_S32S32_S32_inline(Rsp_s32, Delta_s32);

    return(SrvB_SwitchHystLRE_S32_B_inline(X_s32, Lsp_s32, Rsp_s32, State_pb));
}

/* _SRVB_CONTROL_INL_H */
#endif
