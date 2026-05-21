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
# $Namespace_:\Comp\Memlf$ 
# $Class_____:PM$ 
# $Name______:MemIf_Check$ 
# $Variant___:AR40.0.4.0$ 
# $Revision__:0$ 
#**********************************************************************************************************************
#</BASDKey>

package MemIf_Check;
use strict;
use conf_process;


#----------------------------------------------------------------------------------------------------------------------
# EcucIntegerParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structue, e.g. NvMCommon) [IN] 
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
# $_[4]: min allowed value [IN]
# $_[5]: max allowed value [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucIntegerParamDef
{
	# Store supplied information
	my (undef,$ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $min, $max, $multiplicity) = @_; 

	# Validate supplied parameter value and convert into numeric value
	my $result_s = 'not_configured';

	# (1) check if configuration tag NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content})){	
		if ($multiplicity > 0){
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");	
		}else{
			# per definition of me, the defaultvalue (if tag is not configured) is the min. value
			$result_s = $min; 
		}
	}else{
		# (2) copy content of $config_tag_name in a local variable
		$result_s = $ecuc_ph->{$config_tag_name}->{content};
	}

	# (3) check if the configured value is in the allowes range
	if ( ($result_s < $min) || ($result_s > $max) ){
		conf_process::Exit("ERROR ($nameAction_s): $result_s is not in allowed range $config_tag_name\[$min .. $max\]!");		
	}  
		
	$$result_ptr{$config_tag_name} = $result_s;	
}

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucBooleanParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Caller
# $_[1]: Hash to upper structue, e.g. NvMCommon [IN] 
# $_[2]: Name of the invoking action [IN]
# $_[3]: Name of configuration tag which should be checked [IN]
# $_[4]: pointer to a list with allowed values [IN]
# $_[5]: Multiplicity of this TAG
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucBooleanParamDef
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity, $default) = @_; 

	# Validate supplied parameter value and convert into numeric value
	my $ConfValue = 'false';
	
	# (1) check if configuration tag NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content})){
		if ($multiplicity > 0){
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");	
		}else{
			# per definition of me, the defaultvalue (if tag is not configured) is the FALSE
			$ConfValue = $default;
		}	
	}else{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};		
	}

	# (3) check if the configured value is in the allowes range
	if ( ($ConfValue !~ m/true/i) && ($ConfValue !~ m/false/i)){
		conf_process::Exit("ERROR ($nameAction_s): $ConfValue is not in allowed range $config_tag_name\[TRUE | FALSE\]!");		
	}  
		
	$$result_ptr{$config_tag_name} = uc $ConfValue;	
}

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucFloatParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structue, e.g. NvMCommon) [IN] 
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucFloatParamDef
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity) = @_; 

	# Validate supplied parameter value and convert into numeric value
	my $result_s = 'not_configured';
	my $ConfValue = 0;
	# (1) check if configuration tag NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content})){
		if ($multiplicity > 0){
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");			
		}
	}else{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};		
	}
	
	# (3) check if the configured value is in the allowes range
	# ToDo:  Offen, wie ein gültiger Float-Wert geprüft wird!!!!! 
		
	$$result_ptr{$config_tag_name} = $ConfValue;	
}

#----------------------------------------------------------------------------------------------------------------------
# EcucFunctionNameDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structue, e.g. NvMCommon) [IN] 
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucFunctionNameDef
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity) = @_; 

	# Validate supplied parameter value and convert into numeric value
	my $ConfValue;
	
	# (1) check if configuration tag NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content}) ||
	  	($ecuc_ph->{$config_tag_name}->{content} eq '')){
		if ($multiplicity > 0){
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
		}else{
			$ConfValue = "NULL_PTR";	
		}
	}else{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};	
		$ConfValue =~ s/&//g;	
	}

	# (3) check if the configured value is in the allowes range
	# ToDo:  Offen, wie ein gültiger Address/FunktionsNamen-Wert geprüft wird!!!!! 
		
	$$result_ptr{$config_tag_name} = $ConfValue;	
}

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucStringParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structue, e.g. NvMCommon) [IN] 
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucStringParamDef
{
	# Store supplied information
	my (undef, $ecuc_ph, $nameAction_s, $config_tag_name, $result_ptr, $multiplicity) = @_; 

	# Validate supplied parameter value and convert into numeric value
	my $ConfValue;
	
	# (1) check if configuration tag NvMCompiledConfigId exists
	if (!defined($ecuc_ph->{$config_tag_name}->{content}) ||
	  	($ecuc_ph->{$config_tag_name}->{content} eq '')){
		if ($multiplicity > 0){
			conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
		}else{
			$ConfValue = "NULL_PTR";	
		}
	}else{
		# (2) copy content of $config_tag_name in a local variable
		$ConfValue = $ecuc_ph->{$config_tag_name}->{content};		
	}

	# (3) check if the configured value is in the allowes range
	# ToDo:  Offen, wie ein gültiger Address/FunktionsNamen-Wert geprüft wird!!!!! 
		
	$$result_ptr{$config_tag_name} = $ConfValue;	
}

#---------------------------------------------------------------------------------------------------
#anonymous function
#---------------------------------------------------------------------------------------------------
{
  1;
}

####################################################################################################
# END OF FILE ######################################################################################
####################################################################################################


