#<RBHead>
#************************************************************************
#                                                                       *
#                      ROBERT BOSCH GMBH                                *
#                          STUTTGART                                    *
#                                                                       *
#          Alle Rechte vorbehalten - All rights reserved                *
#                                                                       *
#************************************************************************
#
#************************************************************************
#    Administrative Information (automatically filled in by eASEE)      *
#************************************************************************
#
# $Filename__:$
#
# $Author____:$
#
# $Function__:$
#
#************************************************************************
# $Domain____:$
# $User______:$
# $Date______:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
# $Type______:$
# $State_____:$
# $Generated_:$
#************************************************************************
#
# $UniqueName:$
# $Component_:$
#
#
#************************************************************************
#</RBHead>

package Dio_MSCRRegIdxDb_General;

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to get the index for SIUL.GPDI / SIUL.GPDO register
# The lookuptable is is valid and use for all machine types which
# do not have a dedicaded lookuptable (Dio_JDP_UC1_DEVx.pm) in the scripts folder
# This means it contains all the port pins for the biggest package.
# No no conf process abort if smaller packages does not have the
# pins -> Port script will abort.
#
# Parameters:
# $_[0]: Port Name
# $_[1]: Pin Number
#----------------------------------------------------------------------------------------------------------------------

sub GetMSCR_RegIdx
{
    my $port_s = $_[0];
    my $pin_s  = $_[1];

    ##########################################################################################################
    # If the below table is changed, also change it in Dio_GenMSCRLookupTab.pm -> CheckForLogicalConformance #
    ##########################################################################################################
    my %BaseLookUp_h = (
        A =>  0,
        B =>  1,
        C =>  2,
        D =>  3,
        E =>  4,
        F =>  5,
        G =>  6,
        H =>  7,
        I =>  8,
        J =>  9,
        K => 10,
        L => 11,
        M => 12,
        N => 13,
      # O           Not Available
      # P           Not Available
        Q => 14,
        R => 15,
        S => 16,
        T => 17,
      # U           Not Available
        V => 18,
        W => 19,
        X => 20,
        Y => 21,
    );

    if(exists $BaseLookUp_h{$port_s})
    {
    	# Return index and no error message
        return ((($BaseLookUp_h{$port_s} * 16) + $pin_s), undef);
    }
    else
    {
        return(0,
            "# Port $port_s is invalid \n" .
            "# Valid Ports are:    " . join(",", sort(keys(%BaseLookUp_h))) . "\n"
        );
    }
}


# In the past we put an anonymous function at the end of a perl modul which returned 1
# {
#   1;
# }
# but it seems that this only works if the require is in the same sub (same level) which is called by conf_process
# if the require is called from a sub insinde the sub which is called by conf_process this does not work.

# Form: http://perldoc.perl.org/functions/require.html
# The file must return true as the last statement to indicate successful execution of any initialization code,
# so it's customary to end such a file with 1; unless you're sure it'll return true otherwise. But it's better just
# to put the 1; , in case you add more statements.

1;

#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
