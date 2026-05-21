/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Deliveries\DGS_MDG1$
* $Class_____:H$
* $Name______:MemMap_ComM$
* $Variant___:0.1.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/




#if defined (START_WITH_IF)
#elif defined (COMM_START_SEC_VAR_SAVED_ZONE1_8BIT)
   #undef      COMM_START_SEC_VAR_SAVED_ZONE1_8BIT
   #define   MEMMAP_START_SEC_VAR_NOINIT_UNSPECIFIED
#elif defined (COMM_STOP_SEC_VAR_SAVED_ZONE1_8BIT)
   #undef      COMM_STOP_SEC_VAR_SAVED_ZONE1_8BIT
   #define   MEMMAP_STOP_SEC_VAR_NOINIT_UNSPECIFIED
#elif defined (COMM_START_SEC_VAR_8BIT)
   #undef      COMM_START_SEC_VAR_8BIT
   #define   MEMMAP_START_SEC_VAR_UNSPECIFIED
#elif defined (COMM_STOP_SEC_VAR_8BIT)
   #undef      COMM_STOP_SEC_VAR_8BIT
   #define   MEMMAP_STOP_SEC_VAR_UNSPECIFIED
#elif defined (COMM_START_SEC_CONST_UNSPECIFIED)
   #undef      COMM_START_SEC_CONST_UNSPECIFIED
   #define   MEMMAP_START_SEC_CONST_UNSPECIFIED
#elif defined (COMM_STOP_SEC_CONST_UNSPECIFIED)
   #undef      COMM_STOP_SEC_CONST_UNSPECIFIED
   #define   MEMMAP_STOP_SEC_CONST_UNSPECIFIED
#elif defined (COMM_START_SEC_CODE)
   #undef      COMM_START_SEC_CODE
   #define   MEMMAP_START_SEC_CODE
#elif defined (COMM_STOP_SEC_CODE)
   #undef      COMM_STOP_SEC_CODE
   #define   MEMMAP_STOP_SEC_CODE


/* -------------------------------------------------------------------------- */
/* End of module section mapping                                              */
/* -------------------------------------------------------------------------- */

#endif



/*** End of file **************************************************************/
