####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#    __   __   ___  __
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#  C o E n g 
#
####################################################################################################

package coeng_conf_msr_genr;

require Exporter;
use strict;
use Data::Dumper;
use conf_process;





sub PushHDefine {
    # Parameter passing:
    my $self = shift;    

	$self->{'H-Defines'} .= $_[0];
	return $self;
}

sub PushLog {
    # Parameter passing:
    my $self = shift;    

	$self->{'Log'} 	.= $_[0];
	return $self;
}

sub GetLog {
    # Parameter passing:
    my $self 		= shift;    
	return $self->{'Log'};
}

sub new {
    my $invocant 	= shift;
    my $class    	= ref($invocant) || $invocant;
	my $self 		= {};

	$self->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-VARIABLE'} 																					= [];
	$self->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-CALPRM'} 																						= [];
	$self->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-SYSTEMCONST'} 																					= [];
	$self->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-CLASS-INSTANCE'} 																				= [];
	$self->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-COMPU-METHOD'} 																				= [];
	$self->{'SW-DATA-DICTIONARY-SPEC'}->{'SW-SERVICE'} 																						= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-DEF'} 																= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-DESC'} 																= [];	
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-APPLICATION-NOTES'}															= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-OWNED-ELEMENTS'}->{'SW-AXIS-TYPE-REFS'} 							= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-OWNED-ELEMENTS'}->{'SW-CALPRM-REFS'} 								= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-OWNED-ELEMENTS'}->{'SW-CLASS-INSTANCE-REFS'}						= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-OWNED-ELEMENTS'}->{'SW-CLASS-REFS'} 								= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-OWNED-ELEMENTS'}->{'SW-COMPU-METHOD-REFS'} 							= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-OWNED-ELEMENTS'}->{'SW-SERVICE-REFS'} 								= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-OWNED-ELEMENTS'}->{'SW-SYSTEMCONST-REFS'} 							= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-OWNED-ELEMENTS'}->{'SW-VARIABLE-REFS'} 								= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-EXPORTS'}->{'SW-CALPRM-REFS'} 			= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-EXPORTS'}->{'SW-CLASS-INSTANCE-REFS'} 	= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-EXPORTS'}->{'SW-CLASS-REFS'} 			= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-EXPORTS'}->{'SW-COMPU-METHOD-REFS'} 	= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-EXPORTS'}->{'SW-SERVICE-REFS'} 		= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-EXPORTS'}->{'SW-SYSTEMCONST-REFS'} 	= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-EXPORTS'}->{'SW-VARIABLE-REFS'} 		= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{'SW-CALPRM-REFS'} 			= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{'SW-CLASS-INSTANCE-REFS'} 	= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{'SW-CLASS-REFS'} 			= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{'SW-COMPU-METHOD-REFS'} 	= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{'SW-SERVICE-REFS'} 		= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{'SW-SYSTEMCONST-REFS'} 	= [];
	$self->{'SW-COMPONENT-SPEC'}->{'SW-FEATURE-TEMPLATE'}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{'SW-VARIABLE-REFS'} 		= [];
	$self->{'SW-INSTANCE-SPEC'} = [];			# SW-INSTANCE for coeng_auto_pavast.xml
	$self->{'H-Defines'} = '';			# Defines for coeng_auto_conf.h
	$self->{'Log'} = '';	

    bless ($self, $class);
	return $self;
}

####################################################################################################
# Push a MSR element into 'SW-DATA-DICTIONARY-SPEC'
#   
# $_[0] Hash containing the definition of the MSR element
#
####################################################################################################
sub PushMSRDataDictSpec {
    # Parameter passing:
    my 	$self 	= shift;    
    my 	$h   	= $_[0];

    my  $str	.= 	"<$h->{'MSR-TYPE'}>";
    	$str	.= 	"\n  <SHORT-NAME>$h->{'SHORT-NAME'}</SHORT-NAME>";
		$str	.= 	"\n  <CATEGORY>$h->{'CATEGORY'}</CATEGORY>";
		$str	.=	"\n  <SW-CLASS-REF>$h->{'CLASS-REF'}</SW-CLASS-REF>" if (($h->{'MSR-TYPE'} eq 'SW-CLASS-INSTANCE') and (exists $h->{'CLASS-REF'}));
		$str	.=	"\n  <SW-CLASS-ATTR-IMPL-REF>$h->{'CLASS-IMPL'}</SW-CLASS-ATTR-IMPL-REF>"  if (($h->{'MSR-TYPE'} eq 'SW-CLASS-INSTANCE') and (exists $h->{'CLASS-IMPL'}));
	 if ($h->{'MSR-TYPE'} eq 'SW-SERVICE') {	#-------------------------------------------------------------------------------------------------------------#
		$str	.= 	"\n  <SW-SERVICE-RETURN>".
					"\n    <SW-DATA-DEF-PROPS>".
					"\n      <SW-BASE-TYPE-REF>$h->{'BASE-TYPE-REF'}</SW-BASE-TYPE-REF>". # ggf. mit SW-POINTER erweitern
					"\n    </SW-DATA-DEF-PROPS>".
					"\n  </SW-SERVICE-RETURN>".
					"\n  <SW-SERVICE-ARGS>".
					"\n    <SW-SERVICE-ARG>".
					"\n      <SW-DATA-DEF-PROPS>".
					"\n        <SW-BASE-TYPE-REF>uint8</SW-BASE-TYPE-REF>".  # not calibrable
					"\n      </SW-DATA-DEF-PROPS>".
					"\n    </SW-SERVICE-ARG>".
					"\n  </SW-SERVICE-ARGS>".
					"\n  <SW-SERVICE-ACCESSED-ELEMENT-SETS>".
					"\n    <SW-SERVICE-ACCESSED-ELEMENT-SET>".
					"\n      <SW-ACCESSED-VARIABLES>";
	( 	$str	.=	"\n        <SW-ACCESSED-VARIABLE>".
					"\n          <SW-VARIABLE-REF>$h->{'VARIABLE-REF'}[$_]</SW-VARIABLE-REF>".
					"\n          <SW-VARIABLE-USAGE>READ</SW-VARIABLE-USAGE>".
					"\n          <SW-VARIABLE-ACCESS-IMPL>OPTIMIZED</SW-VARIABLE-ACCESS-IMPL>".
					"\n        </SW-ACCESSED-VARIABLE>" ) for (0..$#{$h->{'VARIABLE-REF'}});
		$str	.=	"\n      </SW-ACCESSED-VARIABLES>".
					"\n    </SW-SERVICE-ACCESSED-ELEMENT-SET>".
					"\n  </SW-SERVICE-ACCESSED-ELEMENT-SETS>".
					"\n  <SW-SERVICE-PROPS>".
					"\n    <SW-IMPL-POLICY>MACRO</SW-IMPL-POLICY>". # not calibrable
					"\n  </SW-SERVICE-PROPS>";	}
		$str	.=	"\n  <SW-VALUES-CODED>". 
					"\n    <VF>$h->{'VALUE'}</VF>".
					"\n  </SW-VALUES-CODED> " if (exists $h->{'VALUE'});
		$str	.=	"\n  <SW-DATA-DEF-PROPS>" if (($h->{'MSR-TYPE'} ne 'SW-COMPU-METHOD') and ($h->{'MSR-TYPE'} ne 'SW-SERVICE'));
        $str	.=	"\n    <SW-ADDR-METHOD-REF>$h->{'ADDR-REF'}</SW-ADDR-METHOD-REF>" if (exists $h->{'ADDR-REF'}); 		   			                                        
	    $str	.=	"\n    <SW-BASE-TYPE-REF>$h->{'BASE-TYPE'}</SW-BASE-TYPE-REF>" if (exists $h->{'BASE-TYPE'});
		$str	.=	"\n    <SW-CALIBRATION-ACCESS>$h->{'CALIBRATION'}</SW-CALIBRATION-ACCESS>" if (defined $h->{'CALIBRATION'}); 				  
    if (defined $h->{'CALPRM-AXIS'})  {	#-------------------------------------------------------------------------------------------------------------#
		$str	.=	"\n    <SW-CALPRM-AXIS-SET>";
		foreach (@{$h->{'CALPRM-AXIS'}}) {
		$str	.= 	"\n      <SW-CALPRM-AXIS>";
		$str	.= 	"\n        <SW-AXIS-INDEX>$_->{'AXIS-INDEX'}</SW-AXIS-INDEX>";
		$str	.= 	"\n        <SW-AXIS-INDIVIDUAL>";
		$str	.= 	"\n          <SW-VARIABLE-REFS>"; 
		$str	.= 	"\n            <SW-VARIABLE-REF>$_->{'VARIABLE-REF'}</SW-VARIABLE-REF>" if (exists $_->{'VARIABLE-REF'}); 
		$str	.= 	"\n          </SW-VARIABLE-REFS>";
		$str	.= 	"\n          <SW-COMPU-METHOD-REF>$_->{'METHOD-REF'}</SW-COMPU-METHOD-REF>" if (exists $_->{'METHOD-REF'}); 
		$str	.= 	"\n          <SW-MAX-AXIS-POINTS>$_->{'AXIS-POINTS'}</SW-MAX-AXIS-POINTS>" if (exists $_->{'AXIS-POINTS'}); 
		$str	.= 	"\n        </SW-AXIS-INDIVIDUAL>";
		$str	.= 	"\n        <SW-BASE-TYPE-REF>$_->{'BASE-TYPE'}</SW-BASE-TYPE-REF>" if (exists $_->{'BASE-TYPE'});
		$str	.= 	"\n      </SW-CALPRM-AXIS>";	}
    	$str	.=	"\n    </SW-CALPRM-AXIS-SET>";	}                                             
		$str	.= 	"\n    <SW-CLASS-REF>$h->{'CLASS-REF'}</SW-CLASS-REF>" if (exists $h->{'CLASS-REF'});
		$str	.= 	"\n    <SW-CODE-SYNTAX-REF>$h->{'CODE-SYNTAX'}</SW-CODE-SYNTAX-REF>" if (exists $h->{'CODE-SYNTAX'}); 				  
		$str	.= 	"\n    <SW-COMPU-METHOD-REF>$h->{'METHOD-REF'}</SW-COMPU-METHOD-REF>" if (exists $h->{'METHOD-REF'});       
		$str 	.= 	"\n    <SW-DISPLAY-FORMAT>$h->{'DISPLAY-FORMAT'}</SW-DISPLAY-FORMAT> " if (exists $h->{'DISPLAY-FORMAT'});   
		$str	.= 	"\n    <SW-DATA-CONSTR-REF>$h->{'DATA-CONSTR'}</SW-DATA-CONSTR-REF>" if (exists $h->{'DATA-CONSTR'});
        $str	.= 	"\n    <SW-RECORD-LAYOUT-REF>$h->{'RECORD'}</SW-RECORD-LAYOUT-REF>"  if (exists $h->{'RECORD'}); 
        $str	.= 	"\n    <SW-IMPL-POLICY>$h->{'IMPL-POLICY'}</SW-IMPL-POLICY>"  if (exists $h->{'IMPL-POLICY'});		
        $str	.= 	"\n    <SW-UNIT-REF>$h->{'UNIT-REF'}</SW-UNIT-REF> " if (exists $h->{'UNIT-REF'});								
		$str	.= 	"\n    <SW-VARIABLE-ACCESS-IMPL-POLICY>$h->{'ACCESS-IMPL'}</SW-VARIABLE-ACCESS-IMPL-POLICY>"  if (exists $h->{'ACCESS-IMPL'});
		$str	.= 	"\n  </SW-DATA-DEF-PROPS>" if (($h->{'MSR-TYPE'} ne 'SW-COMPU-METHOD') and ($h->{'MSR-TYPE'} ne 'SW-SERVICE'));
    if (exists $h->{'COMPU-SCALE-VT'})   { #-------------------------------------------------------------------------------------------------------------#
		$str	.= 	"\n  <SW-COMPU-INTERNAL-TO-PHYS> ";
        $str	.= 	"\n    <SW-COMPU-SCALES> ";
        $str	.= 	"\n      <SW-COMPU-SCALE> ".
					"\n        <LOWER-LIMIT>${$h->{'COMPU-SCALE-LIMIT'}}[$_]</LOWER-LIMIT> ".
					"\n        <UPPER-LIMIT>${$h->{'COMPU-SCALE-LIMIT'}}[$_]</UPPER-LIMIT> ". 
					"\n        <SW-COMPU-CONST> ". 
					"\n          <VT>${$h->{'COMPU-SCALE-VT'}}[$_]</VT> ". 
					"\n        </SW-COMPU-CONST> ". 
					"\n      </SW-COMPU-SCALE> " for (0..$#{$h->{'COMPU-SCALE-VT'}});
        $str	.= 	"\n    </SW-COMPU-SCALES> ";                          
		$str	.=	"\n  </SW-COMPU-INTERNAL-TO-PHYS> ";  }
		$str	.=	"\n</$h->{'MSR-TYPE'}>";								
										
	push( @{$self->{'SW-DATA-DICTIONARY-SPEC'}->{$h->{'MSR-TYPE'}}}, $str);
	push( @{$self->{'SW-COMPONENT-SPEC'}->{$h->{'FCT-REF'}}->{'SW-FEATURE-OWNED-ELEMENTS'}->{$h->{'MSR-TYPE'} ."-REFS"}}, 
		  "<". $h->{'MSR-TYPE'}. "-REF>$h->{'SHORT-NAME'}</". $h->{'MSR-TYPE'}. "-REF>");
}

sub PushMSRCompSpecImportRef {
    # Parameter passing:
    my 	$self 	= shift;    
    my 	$h   	= $_[0];
	
	push(	@{$self->{'SW-COMPONENT-SPEC'}->{$h->{'FCT-REF'}}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{$h->{'MSR-TYPE'} ."-REFS"}}, 
		  "<". $h->{'MSR-TYPE'}. "-REF>$h->{'SHORT-NAME'}</". $h->{'MSR-TYPE'}. "-REF>");
}
			
			
####################################################################################################
# Push a MSR SW-Instance
#   
# $_[0] Hash containing the definition of the MSR Chapter
#
####################################################################################################
sub PushMSRSWInst {
    # Parameter passing:
    my 	$self 	= shift;    
    my 	$h   	= $_[0];
	
	my  $str	.=	"<SW-INSTANCE>\n";
        $str	.=	"  <SHORT-NAME>$h->{'SHORT-NAME'}</SHORT-NAME>\n";
        $str	.=	"  <CATEGORY>$h->{'CATEGORY'}</CATEGORY>\n";
        $str	.=	"  <SW-FEATURE-REF>$h->{'FCT-REF'}</SW-FEATURE-REF>\n";
        $str	.=	"  <SW-INSTANCE-PROPS-VARIANTS>\n";
        $str	.=	"    <SW-INSTANCE-PROPS-VARIANT>\n";
        $str	.=	"      <SW-AXIS-CONTS>\n";
		foreach (@{$h->{'SW-AXIS-CONT'}}) {
        $str	.=	"        <SW-AXIS-CONT>\n";
        $str	.=	"          <SW-AXIS-INDEX>$_->{'SW-AXIS-INDEX'}</SW-AXIS-INDEX>\n";
		$str	.=	"          <SW-VALUES-CODED>\n";
		if (($_->{'SW-AXIS-INDEX'} == 0) and ($h->{'CATEGORY'} eq 'MAP_INDIVIDUAL')) {
			for my $y (0..($_->{'AnzY'})-1)	{
		$str	.=	"            <VG>\n"; 
		$str	.=	"            <LABEL>y$y</LABEL>\n";
				for my $x (0..($_->{'AnzX'})-1) {
        $str	.=	"            <V>${$_->{'SW-VALUES-CODED'}}[$y][$x]</V>\n" ;	}
        $str	.=	"            </VG>\n";	}
		} else {
        $str	.=	"            <V>$_</V>\n" foreach (@{$_->{'SW-VALUES-CODED'}});	}
        # $str	.=	"            <V>${$_->{'SW-VALUES-CODED'}}[$_]</V>\n" for (0..$#{$_->{'SW-VALUES-CODED'}});
        $str	.=	"          </SW-VALUES-CODED>\n";	
        $str	.=	"        </SW-AXIS-CONT>\n"; }
        $str	.=	"      </SW-AXIS-CONTS>\n";
        $str	.=	"    </SW-INSTANCE-PROPS-VARIANT>\n";
        $str	.=	"  </SW-INSTANCE-PROPS-VARIANTS>\n";
        $str	.=	"</SW-INSTANCE>";
				
	push(	@{$self->{'SW-INSTANCE-SPEC'}}, $str);
}



# <SW-AXIS-CONT> 
						  # <SW-UNIT-REF>_055</SW-UNIT-REF> 
						  # <SW-AXIS-INDEX>0</SW-AXIS-INDEX> 
						  # <SW-VALUES-PHYS> 
							 # <VG> 
								# <LABEL>y0</LABEL> 
								# <V>4</V> 
								# <V>4</V> 
								# <V>2</V> 
								# <V>2</V> 
								# <V>0</V> 
							 # </VG> 
							 # <VG> 
								# <LABEL>y1</LABEL> 
								# <V>4</V> 
								# <V>3</V> 
								# <V>1</V> 
								# <V>1</V> 
								# <V>0</V> 
							 # </VG> 
						  # </SW-VALUES-PHYS> 
						# </SW-AXIS-CONT>

####################################################################################################
# Push a MSR Chapter
#   
# $_[0] Hash containing the definition of the MSR Chapter
#
####################################################################################################
sub PushMSRChpt {
    # Parameter passing:
    my 	$self	= shift;    
    my 	$h   	= $_[0];
	
	my 	$str	.=	"<CHAPTER SI=\"SW-FUNCTIONAL-DESC\">\n";
		$str	.=	"  <LONG-NAME>\n";
		$str	.=	"    <L-4 L=\"de\">Funktionsverhalten</L-4>\n";
		$str	.=	"    <L-4 L=\"en\">Function behaviour</L-4>\n";
		$str	.=	"  </LONG-NAME>\n";
		$str	.=	"  <SHORT-NAME>". $h->{'SHORT-NAME'} ."</SHORT-NAME>\n";
		$str	.=	"  <LIST TYPE=\"NUMBER\">";
		$str	.=	"    <ITEM>\n".
					"      <P>\n".
					"        <L-1 L=\"de\">$_</L-1>\n".
					"        <L-1 L=\"en\">$_</L-1>\n".
					"      </P>\n".
					"    </ITEM>\n"  foreach (@{$h->{'LIST-ITEMS'}});
		$str	.=	"  </LIST>\n";
		$str	.=	"</CHAPTER>";	
	
	push(	@{$self->{'SW-COMPONENT-SPEC'}->{$h->{'FCT-REF'}}->{'SW-FEATURE-DESC'}}, $str);
}
	
####################################################################################################

####################################################################################################	  
	  
sub GenPaVaStFile {
    # Parameter passing:
    my $self 		= shift;    
    my $tpl   		= $_[0];
	
	# Replace keywords in SW-DATA-DICTIONARY-SPEC
	my $str 	= '';
	foreach (keys(%{$self->{'SW-DATA-DICTIONARY-SPEC'}}))	{
		$str = join("\n", @{$self->{'SW-DATA-DICTIONARY-SPEC'}->{$_}});
		$tpl =~ s/<!--$_-->/$str/g;
	}

	# Replace keywords in SW-COMPONENT-SPEC
		$str = '';
	FEATURE: foreach my $feature (keys %{$self->{'SW-COMPONENT-SPEC'}}) {
		next FEATURE if ($feature eq 'SW-FEATURE-TEMPLATE');
		$str	.=	"<SW-FEATURE>\n";
		$str	.=	"	<SHORT-NAME>$feature</SHORT-NAME>\n";
		$str	.=	"	<CATEGORY>FCT-PART</CATEGORY>\n";
		$str	.=	"	<SW-FEATURE-OWNED-ELEMENTS>\n";
		$str	.=	"		<SW-FEATURE-ELEMENTS>\n";
		for my $msrel ('SW-AXIS-TYPE-REFS','SW-CALPRM-REFS','SW-CLASS-INSTANCE-REFS','SW-CLASS-REFS','SW-SERVICE-REFS','SW-SYSTEMCONST-REFS','SW-VARIABLE-REFS')	{
			if (exists $self->{'SW-COMPONENT-SPEC'}->{$feature}->{'SW-FEATURE-OWNED-ELEMENTS'}->{$msrel})	{
		$str	.=	"			<$msrel>\n";
		$str	.=					join("\n", @{$self->{'SW-COMPONENT-SPEC'}->{$feature}->{'SW-FEATURE-OWNED-ELEMENTS'}->{$msrel}}). "\n";
		$str	.=	"			</$msrel>\n";	}}
		$str	.=	"		</SW-FEATURE-ELEMENTS>\n";
		$str	.=	"	</SW-FEATURE-OWNED-ELEMENTS>\n";
		$str	.=	"	<SW-FEATURE-INTERFACES>\n";
		$str	.=	"		<SW-FEATURE-INTERFACE>\n";
		$str	.=	"			<SHORT-NAME>". $feature ."_auto_Ex</SHORT-NAME>\n";
		$str	.=	"			<CATEGORY>EXPORT</CATEGORY>\n"; 
		$str	.=	"			<SW-INTERFACE-EXPORTS>\n";
		$str	.=	"				<SW-INTERFACE-EXPORT>\n"; 
		$str	.=	"					<SW-INTERFACE-EXPORT-SCOPE>\n";
		$str	.=	"						<SW-INTERFACE-EXPORT-LEVEL>PARENT</SW-INTERFACE-EXPORT-LEVEL> \n";
		$str	.=	"					</SW-INTERFACE-EXPORT-SCOPE>\n";
		$str	.=	"					<SW-FEATURE-ELEMENTS>\n";
		for my $msrel ('SW-CALPRM-REFS','SW-CLASS-INSTANCE-REFS','SW-CLASS-REFS','SW-SERVICE-REFS','SW-SYSTEMCONST-REFS','SW-VARIABLE-REFS')	{
			if (exists $self->{'SW-COMPONENT-SPEC'}->{$feature}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-EXPORTS'}->{$msrel}) {
		$str	.=	"						<$msrel>\n";
		$str	.=								join("\n", @{$self->{'SW-COMPONENT-SPEC'}->{$feature}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-EXPORTS'}->{$msrel}}). "\n";
		$str	.=	"						</$msrel>\n";	}}
		$str	.=	"					</SW-FEATURE-ELEMENTS>\n";
		$str	.=	"				</SW-INTERFACE-EXPORT>\n"; 
		$str	.=	"			</SW-INTERFACE-EXPORTS>\n"; 
		$str	.=	"		</SW-FEATURE-INTERFACE>\n"; 
		$str	.=	"		<SW-FEATURE-INTERFACE>\n";
		$str	.=	"			<SHORT-NAME>". $feature ."_auto_Im</SHORT-NAME><CATEGORY>IMPORT</CATEGORY>\n";
		$str	.=	"			<SW-INTERFACE-IMPORTS>\n"; 
		$str	.=	"				<SW-INTERFACE-IMPORT>\n"; 
        $str	.=	"					<SW-FEATURE-ELEMENTS>\n";
		for my $msrel ('SW-CALPRM-REFS','SW-CLASS-INSTANCE-REFS','SW-CLASS-REFS','SW-SERVICE-REFS','SW-SYSTEMCONST-REFS','SW-VARIABLE-REFS')	{
			if (exists $self->{'SW-COMPONENT-SPEC'}->{$feature}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{$msrel})	{
		$str	.=	"						<$msrel>\n";
		$str	.=								join("\n", @{$self->{'SW-COMPONENT-SPEC'}->{$feature}->{'SW-FEATURE-INTERFACES'}->{'SW-INTERFACE-IMPORTS'}->{$msrel}}). "\n";
		$str	.=	"						</$msrel>\n";	}}
		$str	.=	"					</SW-FEATURE-ELEMENTS>\n";
		$str	.=	"				</SW-INTERFACE-IMPORT>\n";
		$str	.=	"			</SW-INTERFACE-IMPORTS>\n"; 
		$str	.=	"		</SW-FEATURE-INTERFACE>\n";
		$str	.=	"	</SW-FEATURE-INTERFACES>\n";
		$str	.=	"</SW-FEATURE>";
	}
	$tpl=~ s/<!--SW-FEATURE-->/$str/g;

	# Replace keywords in SW-DATA-DICTIONARY-SPEC
	$str 	= '';
	$str = join("\n", @{$self->{'SW-INSTANCE-SPEC'}});
	$tpl =~ s/<!--SW-INSTANCE-->/$str/g;
	
	return $tpl;
}
####################################################################################################

####################################################################################################	  
	  
sub GenFSFile {
    # Parameter passing:
    my $self 	= shift;    
    my $tpl   	= $_[0];
	
	my $str 	= '';

	foreach (keys %{$self->{'SW-COMPONENT-SPEC'}}) {
		$str	.=	"<SW-FEATURE>\n".
					"	<SHORT-NAME>$_</SHORT-NAME>\n".
					"	<CATEGORY>FCT-PART</CATEGORY>\n".
					"	<SW-FEATURE-DESC>\n".
					join( "\n", @{$self->{'SW-COMPONENT-SPEC'}->{$_}->{'SW-FEATURE-DESC'}}) ."\n".
					"  </SW-FEATURE-DESC>\n".
					"</SW-FEATURE>";	
	}
	$tpl =~ s/<!--SW-FEATURE-->/$str/g;
	return $tpl;
}
	
####################################################################################################

####################################################################################################	  
sub GenHConfFile {
    # Parameter passing:
    my $self 	= shift;    
    my $tpl   	= $_[0];
	
	# Replace keywords in *_auto_conf.h 
	$tpl =~ s/<\/DEFINES\/>/$self->{'H-Defines'}/g;
	return $tpl;
}	
	

	  
