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
 * $Namespace_:\Comp\FrTrcv$ 
 * $Class_____:H_TPL$ 
 * $Name______:CanTrcv_Cfg_IntCode$ 
 * $Variant___:AR40.14.0.0$ 
 * $Revision__:0$ 
 **********************************************************************************************************************
</BASDKey>*/

#ifndef CANTRCV_CFG_INTCODE_
# define CANTRCV_CFG_INTCODE_


// define CANTRCV_CFG_STATIC should not be changed
# define CANTRCV_CFG_STATIC static

// adaption to specific SPI commands should be done here
# define CANTRCV_SPI_TRANSMIT(seq) (Spi_RbTransmit(seq))


#endif // CANTRCV_CFG_INTCODE_

/*<BASDKey>
 **********************************************************************************************************************
* $History___:
* 
* AR40.14.0.0; 0     11.07.2014 SUJ1SI
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
