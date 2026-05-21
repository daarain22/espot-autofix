use warnings;
use strict;
use Data::Dumper;
use File::Find;
use File::Basename;

my $PerlScriptDir_s = dirname($0);
my @CSVFiles_a = glob("$PerlScriptDir_s\\*.csv");

foreach my $ExcelExportFile_s (sort(@CSVFiles_a))
{
    my %Mscr_Lookup_h;
    my @FileVersion_s;
    my @CSVContent_s;
    my $FileVersionString;
    my $OutputFileContent_s;
    my $OutputFileName_s = $ExcelExportFile_s;

    # Extract the filenam of the intput file without suffix
    if ($OutputFileName_s =~ /.*\\(.*)\.csv/)
    {
        # Set output filename
        $OutputFileName_s = $1 . ".pm";
    }

    print " Opening $ExcelExportFile_s ...\n";

    open(FILE, "< $ExcelExportFile_s") or die ("Error: Unable to open file $ExcelExportFile_s\n");
    # read file into an array
    @CSVContent_s = <FILE>;
    close FILE;

    # Search for version info in csv file
    foreach my $line_s (@CSVContent_s)
    {
        # skip empty lines
        next if($line_s =~ /^;*$/);
        # Exit if package is found
        last if($line_s =~ /.*pack|pad|mscr.*/i);

        if($line_s =~ /;+(.*?);+/)
        {
            push(@FileVersion_s, $1);
        }
    }

    # Search for pins and their MSCR register
    foreach my $line_s (@CSVContent_s)
    {
        my $Port_s;
        my $Pin_s;
        my @SeperatedLineContent = split(';',$line_s);
        my $PortJdp_s   = $SeperatedLineContent[1];
        my $SIUL_MSCR_s = $SeperatedLineContent[3];
        my $Function_s  = $SeperatedLineContent[5];

        # Extract and store Port and Pin. This is kept until an new valid one is found
        if ((defined $PortJdp_s)&& ($PortJdp_s =~ m/P([A-Z])\[(\d+)\]/))
        {
            $Port_s = $1;
            $Pin_s  = sprintf("%02d",$2);
        }

        # Search for GPIO functionality and update lookup hash
        if ((defined $Function_s) && ($Function_s =~ m/GPIO|GPI|GPO/i))
        {
            $Mscr_Lookup_h{"${Port_s}_${Pin_s}"} = $SIUL_MSCR_s;
            CheckForLogicalConformance($Port_s, $Pin_s, $SIUL_MSCR_s);
        }

    };

    # Sort Keys
    $Data::Dumper::Sortkeys = 1;
    # Add tab character in fornt of each line
    $Data::Dumper::Pad = "\t";

    $FileVersionString = join(" | ", @FileVersion_s);

    my $DirtyWorkaroundForBASDHeaderReplacementAtCheckin_s = "# \$Domain____:\$\n# \$Namespace_:\$\n# \$Class_____:\$\n# \$Name______:\$\n# \$Variant___:\$\n# \$Revision__:\$";

    $OutputFileContent_s = <<EOT;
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
$DirtyWorkaroundForBASDHeaderReplacementAtCheckin_s
#**********************************************************************************************************************
#</BASDKey>

# The following table was extracted from the following Excel Export
# $FileVersionString

package Dio_MSCRRegIdxDb;

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to get the index for SIUL.GPDI / SIUL.GPDO register
# The lookuptable is is valid for a machine type this means it contains
# all the port pins for the biggest package. No conf process abort if
# smaller packages does not have the pins -> Port script will abort.
#
# Parameters:
# \$_[0]: Port Name
# \$_[1]: Pin Number
#----------------------------------------------------------------------------------------------------------------------
sub GetMSCR_RegIdx
{
    my \$Port_s = uc(\$_[0]);
    my \$Pin_s  = sprintf("%02d", \$_[1]);

EOT

    $OutputFileContent_s .= Data::Dumper->Dump([\%Mscr_Lookup_h], ["*MSCRLookup"]);

    $OutputFileContent_s .= <<EOT;

    if(!defined \$MSCRLookup{"\${Port_s}_\${Pin_s}"})
    {
        return(0,
            "# Port: \$Port_s Pin: \$Pin_s is invalid \\n" .
            "# Valid Ports/Pins are:    " . join(",", sort(keys(%MSCRLookup))) . "\\n"
        );
    }

    return (\$MSCRLookup{"\${Port_s}_\${Pin_s}"}, undef);
}

# In the past we put an anonymous function at the end of a perl modul which returned 1
# {
#   1;
# }
# but it seems that this only works if the reqire is in the same sub (same level) which is called by conf_process
# if the require is called from a sub insinde the sub which is called by conf_process this does not work.

# Form: http://perldoc.perl.org/functions/require.html
# The file must return true as the last statement to indicate successful execution of any initialization code,
# so it's customary to end such a file with 1; unless you're sure it'll return true otherwise. But it's better just
# to put the 1; , in case you add more statements.

1;
EOT

    # print $OutputFileContent_s;

    #print "  Detected Version: " . join(" | ", @FileVersion_s) . "\n";
    print " Writing $PerlScriptDir_s\\$OutputFileName_s ...\n";

    open (FILE, "> $PerlScriptDir_s\\$OutputFileName_s") or die ("Error: Unable to open output file $PerlScriptDir_s\\$OutputFileName_s \n");
    print FILE $OutputFileContent_s;
    close (FILE);
}

sub CheckForLogicalConformance
{
    my $Ports_s     = $_[0];
    my $Pin_s       = $_[1];
    my $MSCR_idx_s  = $_[2];

    my $CalculatedIdx_s;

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

    if(exists $BaseLookUp_h{$Ports_s})
    {
        $CalculatedIdx_s = ($BaseLookUp_h{$Ports_s} * 16) + $Pin_s;

        if($MSCR_idx_s != $CalculatedIdx_s)
        {
            print "  Port:$Ports_s Pin:$Pin_s FromExcelExport:$MSCR_idx_s Calculated:$CalculatedIdx_s\n";
        }
    }
    else
    {
        print "  Port:$Ports_s not in BaseLookUp_h (Ports available: " . join(", ", sort(keys(%BaseLookUp_h))) . ")\n";
    }
}
