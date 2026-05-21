#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:BASD$
# $Namespace_:\Comp\rba_BswM_ConfigTools$
# $Class_____:PM$
# $Name______:rba_BswM_ConfigTools_Report_EcucProc$
# $Variant___:AR40.8.0.0$
# $Revision__:0$
#**********************************************************************************************************************
#</BASDKey>

package rba_BswM_ConfigTools_Report_EcucProc;

use strict;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# RunDotToSvg: converts BswM figures
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[1][3]: Destination paths for generated documentation files [OUT]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------

sub RunDotToSvg
{
    print ("===================================================================================================\n");
    print ("Running BswM DOT-to-SVG diagram converter batch...\n");
	my $dirScripts_s = $_[2];
	print $dirScripts_s."\\rba_BswM_ConfigTools_Report_Dot2Svg.bat $_[1][3]\n";
	print qx/$dirScripts_s\\rba_BswM_ConfigTools_Report_Dot2Svg.bat $_[1][3]/;
    print ("Conversion finished.\n");
    print ("===================================================================================================\n");
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
	1;
}
