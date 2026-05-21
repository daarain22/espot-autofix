/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Ifx$
 * $Class_____:H$
 * $Name______:Ifx_DPSearch_Inl$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


#ifndef IFX_DPSEARCH_INL_H
#define IFX_DPSEARCH_INL_H


/*
 **********************************************************************************************************************
 *
 * List of services
 *
* Ifx_Prv_DPSearch_s16_Inl
* Ifx_Prv_DPSearch_s8_Inl
* Ifx_Prv_DPSearch_u16_Inl
* Ifx_Prv_DPSearch_u8_Inl
*
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
 */
LOCAL_INLINE void Ifx_Prv_DPSearch_s16_Inl(Ifx_DPResultU16_Type* const dpResult, sint16 Xin, sint16 N, 
                                           const sint16* X_array);
LOCAL_INLINE void Ifx_Prv_DPSearch_s8_Inl(Ifx_DPResultU16_Type* const dpResult, sint8 Xin, sint8 N, 
                                           const sint8*  X_array);
LOCAL_INLINE void Ifx_Prv_DPSearch_u16_Inl(Ifx_DPResultU16_Type* const dpResult, uint16 Xin, uint16 N, 
                                           const uint16* X_array);
LOCAL_INLINE void Ifx_Prv_DPSearch_u8_Inl(Ifx_DPResultU16_Type* const dpResult, uint8 Xin, uint8 N, 
                                           const uint8* X_array);
LOCAL_INLINE void Ifx_Prv_IndexCalc_s8_Inl(Ifx_DPResultU16_Type* const dpResult, sint8 Xin, sint8 N,
                                           const sint8*  X_array);
LOCAL_INLINE void Ifx_Prv_IndexCalc_u8_Inl(Ifx_DPResultU16_Type* const dpResult, uint8 Xin, uint8 N,
                                           const uint8* X_array);
LOCAL_INLINE void Ifx_Prv_Copy32(uint32* xDest_pu32, const uint32* xSrc_pcu32);
/*
 **********************************************************************************************************************
 * Implementations
 **********************************************************************************************************************
 */
/**
 **********************************************************************************************************************
 * Ifx_Prv_Copy32
 *
 * \brief 32bit copy action.
 *
 * \param   xDest_pu32      destination address
 * \param   xSrc_pcu32      source address
 **********************************************************************************************************************
 */
LOCAL_INLINE void Ifx_Prv_Copy32(uint32* xDest_pu32, const uint32* xSrc_pcu32)
{
    *xDest_pu32 = *xSrc_pcu32;
}
/**
 **********************************************************************************************************************
 * Ifx_DPSearch_s16
 *
 * \brief Searches the position of input within the given sint16 distribution and returns information that is
 * necessary for interpolation of goups of curves and maps.
 *
 * Scans through the distribution array X and returns the index of the setpoint (sample before Xin)
 * and the ratio of distance input to setpoint and setpoint to next setpoint.
 *
 * Calculation:
 *   index = Index of setpoint (sample before Xin)
 *   ratio = (Xin - X[index]) / (X[index+1] - X[index])
 *
 * The physical ratio can only be: 0<= ratio <1. The ratio "0" indicates that Xin exactly
 * matches a sample in the distribution.
 *
 * Record-Layout: RB_Axis_S16
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 32767.
 *   - A physical ratio of "1" is not possible due to integer scaling.
 *   - The value of the ratio is scaled by 2^16 and it can be truncated due to integer division.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * Resources:
 *   - 4 bytes per search result
 *
 * \param     Ifx_DPResultU16_Type* const dpResult      Pointer to return-structure for index before X and ratio
 * \param     sint16                        Xin         Input to distribution
 * \param     sint16                        N           Number of samples
 * \param     const sint16*                 X_array     Pointer to distribution
 * \return    void                                      Returns over structure parameter
 **********************************************************************************************************************
 */
LOCAL_INLINE void Ifx_Prv_DPSearch_s16_Inl(Ifx_DPResultU16_Type* const dpResult, sint16 Xin, sint16 N, 
                                           const sint16* X_array)
{
    uint32 temp_u32 = 0UL;
    Ifx_DPResultU16_Type dpResultCopy;
    dpResultCopy.Index = 0U;        
    dpResultCopy.Ratio = 0U;
    
    /* check if input is out of lower range of distribution */
    if (Xin > *X_array)
    {
        /* check if input is out of upper range of distribution */
        if (Xin >= X_array[N-1])
        {
            temp_u32 = ((uint16)N-1u);
        }
        else
        {
        
            /* MR12 RULE 10.8 VIOLATION: The composite expression will not go negative */
            temp_u32 = (((uint32)(Xin - X_array[0]) * (uint32)N) / (uint32)(X_array[N-1] - X_array[0]));

            if(Xin != X_array[temp_u32])
            {
                if (Xin < X_array[temp_u32])
                {
                    --temp_u32;
                    while(X_array[temp_u32] > Xin)
                    {
                        --temp_u32;
                    }
                }
                else
                {
                    ++temp_u32;
                    while(X_array[temp_u32] < Xin)
                    {
                        ++temp_u32;
                    }
                    
                    if(Xin < X_array[temp_u32])
                    {
                        temp_u32--;
                    }
                }
            
                if(Xin != X_array[temp_u32])
                {            
                    /* MR12 RULE 10.8 VIOLATION: The composite expression will not go negative */
                    dpResultCopy.Ratio = (uint16)((((uint32)(Xin - X_array[temp_u32])) << 16u)
                    
                    /* MR12 RULE 10.8 VIOLATION: The composite expression will not go negative */
                                        / ((uint32)(X_array[(temp_u32 + 1u)] - X_array[temp_u32])));
                }
            }  
        }
    }
    dpResultCopy.Index = (uint16)temp_u32;
    
    /* 1. Load the calculated index and ratio into the global structure. This is done by loading the values to the 
          temporary structure which has the Index and Ratio
       2. This loading will take single instruction to load the values into global structure thus ensuring data 
          consistency and re-entrancy */
    /* 32-bit copy action of 32-bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)dpResult, (void*)&dpResultCopy);   
}

/**
 **********************************************************************************************************************
 * Ifx_DPSearch_s8
 *
 * \brief Searches the position of input within the given sint8 distribution and returns information that is
 * necessary for interpolation of goups of curves and maps.
 *
 * Scans through the distribution array X and returns the index of the setpoint (sample before Xin)
 * and the ratio of distance input to setpoint and setpoint to next setpoint.
 *
 * Calculation:
 *   index = Index of setpoint (sample before Xin)
 *   ratio = (Xin - X[index]) / (X[index+1] - X[index])
 *
 * The physical ratio can only be: 0<= ratio <1. The ratio "0" indicates that Xin exactly
 * matches a sample in the distribution.
 *
 * Record-Layout: RB_Axis_S8
 *
 * Restrictions:
 *   - Negative values and null are not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 127.
 *   - A physical ratio of "1" is not possible due to integer scaling.
 *   - The value of the ratio is scaled by 2^16 and it can be truncated due to integer division.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * Resources:
 *   - 4 bytes per search result
 *
 * \param     Ifx_DPResultU16_Type* const dpResult       Pointer to return-structure for index before X and ratio
 * \param     sint8                         Xin          Input value that is searched for in the distribution
 * \param     sint8                         N            Number of samles
 * \param     const sint8 *                 X_array      Pointer to distribution
 * \return    void                                       Returns over structure parameter
 **********************************************************************************************************************
 */
 
LOCAL_INLINE void Ifx_Prv_DPSearch_s8_Inl(Ifx_DPResultU16_Type* const dpResult, sint8 Xin, sint8 N, 
                                          const sint8*  X_array)
{
    uint32 temp_u32 = 0UL;
    Ifx_DPResultU16_Type dpResultCopy;
    dpResultCopy.Index = 0U;        
    dpResultCopy.Ratio = 0U;
    
    /* check if input is out of lower range of distribution */
    if (Xin > *X_array)
    {
        /* check if input is out of upper range of distribution */
        if (Xin >= X_array[N-1])
        {
            temp_u32 = ((uint16)N-1u);
        }
        else
        {
            /* MR12 RULE 10.8 VIOLATION: The composite expression will not go negative */
            temp_u32 = (((uint32)(Xin - X_array[0]) * (uint32)N) / (uint32)(X_array[N-1] - X_array[0]));

            if(Xin != X_array[temp_u32])
            {
                if (Xin < X_array[temp_u32])
                {
                    --temp_u32;
                    while(X_array[temp_u32] > Xin)
                    {
                        --temp_u32;
                    }
                }
                else
                {
                    ++temp_u32;
                    while(X_array[temp_u32] < Xin)
                    {
                        ++temp_u32;
                    }
                    
                    if(Xin < X_array[temp_u32])
                    {
                        temp_u32--;
                    }
                }
            
                if(Xin != X_array[temp_u32])
                {   
                    /* MR12 RULE 10.8 VIOLATION: The composite expression will not go negative */
                    dpResultCopy.Ratio = (uint16)((((uint32)(Xin - X_array[temp_u32])) << 16u)
                    
                    /* MR12 RULE 10.8 VIOLATION: The composite expression will not go negative */
                                        / ((uint32)(X_array[(temp_u32 + 1u)] - X_array[temp_u32])));
                }
            }
        }
    }
    dpResultCopy.Index = (uint16)temp_u32;
        
    /* 1. Load the calculated index and ratio into the global structure. This is done by loading the values to the 
          temporary structure which has the Index and Ratio
       2. This loading will take single instruction to load the values into global structure thus ensuring data 
          consistency and re-entrancy */
    /* 32-bit copy action of 32-bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)dpResult, (void*)&dpResultCopy);
}
/**
 **********************************************************************************************************************
 * Ifx_DPSearch_u16
 *
 * \brief Searches the position of input within the given uint16 distribution and returns information that is
 * necessary for interpolation of goups of curves and maps.
 *
 * Scans through the distribution array X and returns the index of the setpoint (sample before Xin)
 * and the ratio of distance input to setpoint and setpoint to next setpoint.
 *
 * Calculation:
 *   index = Index of setpoint (sample before Xin)
 *   ratio = (Xin - X[index]) / (X[index+1] - X[index])
 *
 * The physical ratio can only be: 0<= ratio <1. The ratio "0" indicates that Xin exactly
 * matches a sample in the distribution.
 *
 * Record-Layout: RB_Axis_U16
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 65535.
 *   - A physical ratio of "1" is not possible due to integer scaling.
 *   - The value of the ratio is scaled by 2^16 and it can be truncated due to integer division.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * Resources:
 *   - 4 bytes per search result
 *
 * \param     Ifx_DPResultU16_Type* const dpResult       Pointer to return-structure for index before X and ratio
 * \param     uint16                        Xin          Input value that is searched for in the distribution
 * \param     uint16                        N            Number of samles
 * \param     const uint16*                 X_array      Pointer to distribution
 * \return    void                                       Returns over structure parameter
 **********************************************************************************************************************
 */
LOCAL_INLINE void Ifx_Prv_DPSearch_u16_Inl(Ifx_DPResultU16_Type* const dpResult, uint16 Xin, uint16 N, 
                                           const uint16* X_array)
{
    uint32 temp_u32 = 0UL;
    /* Temporary structure to local calculation */
    Ifx_DPResultU16_Type dpResultCopy;

    dpResultCopy.Index = 0U;        
    dpResultCopy.Ratio = 0U;   

    /* check if input is out of lower range of distribution */
    if (Xin > *X_array)
    {
        /* check if input is out of upper range of distribution */
        if (Xin >= X_array[N-1])
        {
            temp_u32 = ((uint16)N-1u);
        }
        else
        {
            temp_u32 = (((uint32)(Xin - X_array[0]) * (uint32)N) / (uint32)(X_array[N-1] - X_array[0]));

            if(Xin != X_array[temp_u32])
            {
                if (Xin < X_array[temp_u32])
                {
                    --temp_u32;
                    while(X_array[temp_u32] > Xin)
                    {
                        --temp_u32;
                    }
                }
                else
                {
                    ++temp_u32;
                    while(X_array[temp_u32] < Xin)
                    {
                        ++temp_u32;
                    }
                    
                    if(Xin < X_array[temp_u32])
                    {
                        temp_u32--;
                    }
                }
            
                if(Xin != X_array[temp_u32])
                {
                    dpResultCopy.Ratio = (uint16)((((uint32)(Xin - X_array[temp_u32])) << 16u)
                                        / ((uint32)(X_array[(temp_u32 + 1u)] - X_array[temp_u32])));
                }
            }               
        }
    }
    dpResultCopy.Index = (uint16)temp_u32;
        
    /* 1. Load the calculated index and ratio into the global structure. This is done by loading the values to the 
          temporary structure which has the Index and Ratio
       2. This loading will take single instruction to load the values into global structure thus ensuring data 
          consistency and re-entrancy */
    /* 32-bit copy action of 32-bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)dpResult, (void*)&dpResultCopy); 
}


/**
 **********************************************************************************************************************
 * Ifx_DPSearch_u8
 *
 * \brief Searches the position of input within the given uint8 distribution and returns information that is
 * necessary for interpolation of goups of curves and maps.
 *
 * Scans through the distribution array X and returns the index of the setpoint (sample before Xin)
 * and the ratio of distance input to setpoint and setpoint to next setpoint.
 *
 * Calculation:
 *   index = Index of setpoint (sample before Xin)
 *   ratio = (Xin - X[index]) / (X[index+1] - X[index])
 *
 * The physical ratio can only be: 0<= ratio <1. The ratio "0" indicates that Xin exactly
 * matches a sample in the distribution.
 *
 * Record-Layout: RB_Axis_U8
 *
 * Restrictions:
 *   - Null is not allowed for number of samples N. Behaviour is not specified.
 *   - The minimum allowed value of N is 1. The maximum allowed value of N is 255.
 *   - A physical ratio of "1" is not possible due to integer scaling.
 *   - The value of the ratio is scaled by 2^16 and it can be truncated due to integer division.
 *
 * Dependencies:
 *   - Uses structure Ifx_DPResultU16_Type
 *
 * Resources:
 *   - 4 bytes per search result
 *
 * \param     Ifx_DPResultU16_Type* const dpResult       Pointer to return-structure for index before X and ratio
 * \param     uint8                         Xin          Input value that is searched for in the distribution
 * \param     uint8                         N            Number of samles
 * \param     const uint8 *                 X_array      Pointer to distribution
 * \return    void                                       Returns over structure parameter
 **********************************************************************************************************************
 */
LOCAL_INLINE void Ifx_Prv_DPSearch_u8_Inl(Ifx_DPResultU16_Type* const dpResult, uint8 Xin, uint8 N, 
                                          const uint8* X_array)
{
    uint32 temp_u32 = 0UL;
    /* Temporary structure to local calculation */
    Ifx_DPResultU16_Type dpResultCopy;

    dpResultCopy.Index = 0U;        
    dpResultCopy.Ratio = 0U;   

    /* check if input is out of lower range of distribution */
    if (Xin > *X_array)
    {
        /* check if input is out of upper range of distribution */
        if (Xin >= X_array[N-1])
        {
            temp_u32 = ((uint16)N-1u);
        }
        else
        {
            temp_u32 = (((uint32)(Xin - X_array[0]) * (uint32)N) / (uint32)(X_array[N-1] - X_array[0]));

            if(Xin != X_array[temp_u32])
            {
                if (Xin < X_array[temp_u32])
                {
                    --temp_u32;
                    while(X_array[temp_u32] > Xin)
                    {
                        --temp_u32;
                    }
                }
                else
                {
                    ++temp_u32;
                    while(X_array[temp_u32] < Xin)
                    {
                        ++temp_u32;
                    }
                    
                    if(Xin < X_array[temp_u32])
                    {
                        temp_u32--;
                    }
                }
            
                if(Xin != X_array[temp_u32])
                {
                    dpResultCopy.Ratio = (uint16)((((uint32)(Xin - X_array[temp_u32])) << 16u)
                                        / ((uint32)(X_array[(temp_u32 + 1u)] - X_array[temp_u32])));
                }
            }
        }
    }
    dpResultCopy.Index = (uint16)temp_u32;
        
    /* 1. Load the calculated index and ratio into the global structure. This is done by loading the values to the 
          temporary structure which has the Index and Ratio
       2. This loading will take single instruction to load the values into global structure thus ensuring data 
          consistency and re-entrancy */
    /* 32-bit copy action of 32-bit aligned structure is required for data consistency */
    /* MR12 RULE 11.5 VIOLATION: Pointer to void to a pointer to object type is required. */
    Ifx_Prv_Copy32((void*)dpResult, (void*)&dpResultCopy); 
}

/*********************************************************************************************************************/

/* Auxiliary function to calculate the interpolation index */
LOCAL_INLINE void Ifx_Prv_IndexCalc_s8_Inl(Ifx_DPResultU16_Type* const dpResult, sint8 Xin, sint8 N, 
                                           const sint8*  X_array)
{
    uint32 temp_u32;
    
    dpResult->Index = 0;

    /* check if input is out of lower range of distribution */
    if (Xin > *X_array)
    {
        /* check if input is out of upper range of distribution */
        if (Xin >= X_array[N-1])
        {
            dpResult->Index = ((uint16)N-1u);
        }
        else
        {
            /* MR12 RULE 10.8 VIOLATION: The composite expression will not go negative */
            temp_u32 = (((uint32)(Xin - X_array[0]) * (uint32)N) / (uint32)(X_array[N-1] - X_array[0]));

            if(Xin != X_array[temp_u32])
            {
                if (Xin < X_array[temp_u32])
                {
                    --temp_u32;
                    while(X_array[temp_u32] > Xin)
                    {
                        --temp_u32;
                    }
                }
                else
                {
                    ++temp_u32;
                    while(X_array[temp_u32] < Xin)
                    {
                        ++temp_u32;
                    }
                    
                    if(Xin < X_array[temp_u32])
                    {
                        temp_u32--;
                    }
                }
            }
                
            dpResult->Index = (uint16) temp_u32;
        }
    }
}

/*********************************************************************************************************************/

/* Auxiliary function to calculate the interpolation index */
LOCAL_INLINE void Ifx_Prv_IndexCalc_u8_Inl(Ifx_DPResultU16_Type* const dpResult, uint8 Xin, uint8 N, 
                                           const uint8* X_array)
{
    uint32 temp_u32;
    
    dpResult->Index = 0;
    dpResult->Ratio = 0;

    /* check if input is out of lower range of distribution */
    if (Xin > *X_array)
    {
        /* check if input is out of upper range of distribution */
        if (Xin >= X_array[N-1])
        {
            dpResult->Index = ((uint16)N-1u);
        }
        else
        {
            temp_u32 = (((uint32)(Xin - X_array[0]) * (uint32)N) / (uint32)(X_array[N-1] - X_array[0]));

            if(Xin != X_array[temp_u32])
            {
                if (Xin < X_array[temp_u32])
                {
                    --temp_u32;
                    while(X_array[temp_u32] > Xin)
                    {
                        --temp_u32;
                    }
                }
                else
                {
                    ++temp_u32;
                    while(X_array[temp_u32] < Xin)
                    {
                        ++temp_u32;
                    }
                    
                    if(Xin < X_array[temp_u32])
                    {
                        temp_u32--;
                    }
                }
            }
                
            dpResult->Index = (uint16) temp_u32;
        }
    }
}

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.10.0.0; 0     26.07.2015 NDI1COB
 *   Updated for MISRA 2012 warnings
 * 
 * AR40.9.1.1; 1     01.07.2015 NDI1COB
 *   updated for Review comments
 * 
 * AR40.9.1.1; 0     30.06.2015 NDI1COB
 *   To provide atomicity while accessing global structures
 * 
 * AR40.9.0.0; 0     28.01.2015 MRE1COB
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Ifx_DPSearch_Inl$
 **********************************************************************************************************************
</BASDKey>*/

/* IFX_DPSEARCH_INL_H */
#endif
