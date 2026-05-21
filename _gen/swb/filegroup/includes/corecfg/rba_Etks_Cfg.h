/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_Etks$
 * $Class_____:HT$
 * $Name______:rba_Etks_Cfg$
 * $Variant___:AR40.1.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef RBA_ETKS_CFG_H
#define RBA_ETKS_CFG_H

/*!
 * \rba_comp rba_Etks
 *  @{
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* Generated defines */
#define RBA_ETKS_VERSION_INFO_API STD_ON  
#define RBA_ETKS_DEV_ERROR_DETECT STD_ON  
#define RBA_ETKS_CALWUP_ENABLE    STD_ON  
#define RBA_ETKS_LFASTSUPPORT     STD_OFF 
#define RBA_ETKS_TBM_ENABLE       STD_OFF 



#define RBA_ETKS_ENABLE


#define RBA_ETKS_EMUHANDLEMETHOD RBA_ETKS_EMUHANDLEMETHOD_OMDV1




#ifdef RBA_ETKS_ENABLE

#define RBA_ETKS_FIRST_INIT Rba_Etks_FirstInit()

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


/* RBA_ETKS_ENABLE */
#endif

/*! @} */

/* RBA_ETKS_CFG_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.1.0.0; 0     04.07.2013 AWL2SI
*   After review
* 
* AR40.0.2.0; 2     15.05.2012 CM72FE
*   BASD_TRANSFER_2012_05
* 
* AR40.0.2.0; 1     20.03.2012 CM72FE
*   monthly update
* 
* AR40.0.2.0; 0     12.12.2011 CM72FE
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_Etks_Cfg$
**********************************************************************************************************************
</BASDKey>*/
