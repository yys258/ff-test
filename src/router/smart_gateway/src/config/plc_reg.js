
var PLC_IEC_101_MASTER="5";
var PLC_IEC_104_MASTER="6";
var PLC_TYPE_DNP3="28";
var PLC_TYPE_INVANCE_H1UH2U_RTU="33";
var PLC_TYPE_INVANCE_H1UH2U_TCP="34";
var PLC_TYPE_INVANCE_H3U_RTU="35";
var PLC_TYPE_INVANCE_H3U_TCP="36";
var PLC_TYPE_INVANCE_H5U_RTU="37";
var PLC_TYPE_INVANCE_H5U_TCP="38";
var PLC_TYPE_CJT188="41";
var PLC_TYPE_PANASONIC_FPX="44";
var PLC_TYPE_OMRON_CJ_CS_TCP="45";
var PLC_TYPE_MITSUBSHI_MELSEC_ETHBIN="46";
var PLC_TYPE_MITSUBSHI_MELSEC_ETHASCII="47";
var PLC_TYPE_FATEK="48";
var PLC_TYPE_DELTA_DVP_MDBSTCP="49";
var PLC_TYPE_FX3U_ETH="51";
var PLC_DELTA_AS228T_TCP="52";
var PLC_TYPE_MITSUBISHI_Q02U="53";
var PLC_TYPE_MITSUBISHI_MELSEC4C_QL="54";
var PLC_TYPE_PANASONIC_FPX_ETH="55";
var PLC_TYPE_KEWEI_LP_MDBSRTU="56";
var PLC_TYPE_KEWEI_LP="57";
var PLC_TYPE_MODBUS_ASCII="58";
var PLC_TYPE_BACNET="59";
var PLC_TYPE_ROCKWELL_MIRCOLOGIX="61";
var PLC_TYPE_PROFINET="62";

var s_bit;
var s_16bit;
var s_32bit;

function get_reg_type(devtype, idx)
{
	var regtyp="None";

	if(devtype=="11"||devtype=="10"||devtype=="17"||devtype=="3"||devtype=="7"||devtype==PLC_TYPE_PROFINET) {
		regtyp = "s7_300_addrtype"+idx;
	}
	else if(devtype=="29"||devtype==PLC_TYPE_FX3U_ETH||devtype=="30"||devtype=="4"
	||devtype==PLC_TYPE_MITSUBSHI_MELSEC_ETHBIN||devtype==PLC_TYPE_MITSUBSHI_MELSEC_ETHASCII
		||devtype==PLC_TYPE_MITSUBISHI_MELSEC4C_QL||devtype==PLC_TYPE_MITSUBISHI_Q02U
		||devtype=="39") {
		regtyp = "fx1s_addrtype"+idx;
	}
	else if(devtype=="13"||devtype=="14") {
		regtyp = "ls_addrtype"+idx;
	}
	else if(devtype=="0"||devtype=="12") {
		regtyp = "mdbs_func";
	}
	else if(devtype=="1") {
		regtyp ="addrtype"+idx;
	}
	else {
		regtyp = "tm200_addrtype"+idx;
	}
	
    	return regtyp;
}

function get_data_length(idxval)
{
	var datalen = 1;
	if(idxval=="0") {
		datalen=1;
	}else if(idxval=="1"||idxval=="2"||idxval=="3"||idxval=="8"||idxval=="10"||idxval=="12"){
		datalen=2;
	}else {
		datalen =4;
	}
	return datalen;
	
}

function get_reg_str(devtype,usecom)
{
	if(devtype=="11") {
			//s1200
			s_bit =["I.B(4095.7)","Q.B(4095.7)","M.B(8192.7)","DBn_DBX(65535.7)"];
			s_16bit =["IW(4095)","QW(4095)","MW(65530)","DBn.DBW(65534)"];
			s_32bit =["IW(4095)","QW(4095)","MW(65530)","DBn.DBW(65534)","ID(4095)","QD(4095)","MD(65530)","DBn.DBD(65532)"];
	}else if(devtype=="10"||devtype=="17") {
			//smt 200
				s_bit =["V.B(81919.7)","M.B(31.7)","Q.B(127.7)","I.B(127.7)","SM.B(4399.7)",
			"S.B(255.7)","Tim.B(255)","Cnt.B(255)"];
				s_16bit =["VW(65534)","MW(30)","QW(14)","IW(14)","SMW(548)","SW(30)","VBYTE(65534)","MBYTE(30)",
			"QBYTE(14)","IBYTE(14)","SMBYTE(548)","SBYTE(30)","Cnt(255)","Tim(255)","AIW(62)","AQW(62)"];
				s_32bit =["VW(65534)","MW(30)","QW(14)","IW(14)","SMW(548)","SW(30)","VBYTE(65534)","MBYTE(30)",
			"QBYTE(14)","IBYTE(14)","SMBYTE(548)","SBYTE(30)","Cnt(255)","Tim(255)","AIW(62)","AQW(62)","VD(65532)",
			"MD(28)","QD(12)","ID(12)","SMD(546)","SD(28)"];

	}
	else if(devtype==PLC_TYPE_PROFINET) {
		s_bit =["DO","DI"];
		s_16bit =["AO","AI"];
		s_32bit =["AO","AI"];
	}
	else if(devtype=="1") {
		//s7200-ppi
		s_bit =["V","M","Q","I","SM","S","AI","AQ","C","T"];
		s_16bit =["V","M","Q","I","SM","S","AI","AQ","C","T"];
		s_32bit =["V","M","Q","I","SM","S","AI","AQ","C","T"];
	}
	else if(devtype=="3"||devtype=="7") {
		//s7300
		s_bit =["I.B(4094.7)","Q.B(4094.7)","M.B(4094.7)","DBn_DBX(65534.7)"];
		s_16bit =["IW(4094)","QW(4094)","MW(4094)","DBn_DBW(65534)"];
		s_32bit =["IW(4094)","QW(4094)","MW(4094)","DBn_DBW(65534)","ID(4094)","QD(4094)","MD(4094)","DBn_DBD(65534)"];
		if(usecom==1) {
			s_16bit =["IW(4094)","QW(4094)","MW(4094)","DBn.DBW(65534)"];
			s_32bit =["IW(4094)","QW(4094)","MW(4094)","ID(4094)","QD(4094)","MD(4094)","DBn.DBD(65534)", "DBn.DBW(65534)"];
		}
	}
	else if(devtype=="29"||devtype==PLC_TYPE_FX3U_ETH) {
		//FX-3U-3G
		if(devtype==PLC_TYPE_FX3U_ETH) {
			s_bit =["S(4095)","D_b(0.0~127999.F)","SM(8000~8511)",
				"C(255)", "T(511)", "M(7999)","Y(377)","X(377)"];
			s_16bit =["CV(199)","SD(8000~8511)","R(32767)","TV(551)",
				"D(7999)", "T_w(511)"];
			
			s_32bit =["CV2(200~255)","CV(199)","SD(8000~8511)","R(32767)",
				"TV(551)","D(7999)"];

		}else {
			s_bit =["S(4095)","D_b(0.0~127999.F)","SM(8000~9999)",
				"C_b(255)", "T_b(511)", "M(7999)","Y(764)","X(764)"];
			s_16bit =["R(32767)","SD(8000~8511)","D_w(7999)",
				"C_w(199)", "T_w(511)"];
			
			s_32bit =["C_d(200~255)","R(32767)","SD(8000~8511)","D_w(7999)",
				"C_w(199)","T_w(511)"];
		}
	}
	else if(devtype=="30"||devtype=="4"||devtype==PLC_TYPE_MITSUBSHI_MELSEC_ETHBIN||devtype==PLC_TYPE_MITSUBSHI_MELSEC_ETHASCII
		||devtype==PLC_TYPE_MITSUBISHI_MELSEC4C_QL||devtype==PLC_TYPE_MITSUBISHI_Q02U) {
		if(devtype=="30") {
			s_bit =["X(177777)","Y(177777)","M(65535)","SM(65535)","L(65535)","F(65535)",
				"B(FFFF)","TS(65535)","TC(65535)", "SS(65535)","SC(65535)","CS(65535)","CC(65535)",
				"SB(FFFF)","S(65535)", "LCS(65535)", "LCC(65535)"];
			s_16bit =["R(65535)",  "Z(65535)", "CN(65535)",  "SN(65535)", "TN(65535)", "SW(FFFF)", "W(FFFF)", "SD(65535)", 
				"D(65535)"];
			s_32bit =["LZ(1)", "LCN(393216)", "R(65535)",  "Z(65535)", "CN(65535)", "SN(65535)", 
				"TN(65535)", "SW(FFFF)", "W(FFFF)", "SD(65535)", "D(65535)"];
		}else if(devtype==PLC_TYPE_MITSUBSHI_MELSEC_ETHBIN||devtype==PLC_TYPE_MITSUBSHI_MELSEC_ETHASCII||
		     devtype==PLC_TYPE_MITSUBISHI_MELSEC4C_QL||devtype==PLC_TYPE_MITSUBISHI_Q02U) {
			s_bit =["DY(FFFF)","DX(FFFF)","S(65535)","SB(FFFF)","CC(65535)","CS(65535)",
			"SC(65535)","SS(65535)","TC(65535)", "TS(65535)","B(FFFF)","V(65535)","F(65535)",			"L(65535)","SM(65535)", "M(65535)", "Y(FFFF)", "X(FFFF)"];
			s_16bit =["ZR(FFFF)",  "R(65535)", "Z(65535)",  "CN(65535)", "SN(65535)", "TN(65535)", "SW(FFFF)", "W(FFFF)", 
			"SD(65535)", "D(65535)"];
			s_32bit =["ZR(FFFF)",  "R(65535)", "Z(65535)",  "CN(65535)", "SN(65535)", "TN(65535)", "SW(FFFF)", "W(FFFF)", 
			"SD(65535)", "D(65535)"];
		}
		else {
			s_bit =["X(571)","Y(571)","M(7999)","S(0~9999)","SM(8000~9999)", "T_b(255)", "C_b(255)"];
			s_16bit = ["D_w(7999)","SD(8000~8511)","C_w(199)","T_w(511)"];
			s_32bit =["D_w(7999)","SD(8000~8511)","C_w(199)", "C_dw(200~255)", "T_w(0~255)"];
		}
	}
	else if(devtype=="39") {
		//Mitsubishi_Q02
		s_bit =["DY(7FF)","DX(7FF)","SB(3FF)","CC(512)","CS(512)","S(8192)",
			"TC(512)","TS(512)","B(7FF)", "V(1023)","F(1023)","L(2047)","M(61439)",
			"Y(7FF)","X(7FF)", "SM(1023)"];
		s_16bit =["R(2097151)",  "SN(23087)", "ZR(1042431)",  "Z(9)", "SW(3FF)", "CN(511)", "TN(511)", "W(7FF)", 
			"D(11136)", "SD(1023)"];
		s_32bit = s_16bit;
	}
	else if(devtype=="13"||devtype=="14") {
		if(usecom) {
			s_bit= ["L_Bit", "C_Bit","T_Bit", "F_Bit", "K_Bit", "M_Bit"];
			s_16bit= ["DW","LW","CW","TW","FW","KW","PW"];
			s_32bit = s_16bit;
		}else {
			s_bit= ["L_Bit", "C_Bit","T_Bit", "F_Bit", "K_Bit", "M_Bit", "Z_Bit", "S_Bit","N_Bit","D_Bit","R_Bit","U_Bit"];
			s_16bit= ["DW","LW","CW","TW","FW","KW","PW","ZW","NW","RW","UW"];
			s_32bit = s_16bit;
		}
	}
	else if(devtype=="15"||devtype=="16") {
		s_bit= ["%QX", "%IX","%MX", "%MULTI"];
		s_16bit= ["%M"];
		s_32bit = s_16bit;
	}
	else if(devtype=="18"||devtype=="19"||devtype=="20"||devtype=="21") {
		s_bit= ["%QX", "%IX","%MX"];
		s_16bit= ["%QW", "%IW", "%MW", "%MD"];
		s_32bit = ["%QW", "%IW", "%MW"];
	}
	else if(devtype=="31"||devtype==PLC_TYPE_DELTA_DVP_MDBSTCP||devtype==PLC_DELTA_AS228T_TCP) {
		if(devtype==PLC_DELTA_AS228T_TCP) {
			s_bit =["X_bit(63.15)","Y_bit(63.15)","M_bit(8191)","SM_bit(4096)","S_bit(2047)","T_bit(511)","C_bit(511)","HC_bit(255)"];
			s_16bit =["X_Word(63)",  "Y_Word(63)", "SR_Word(2047)","D_Word(29999)",  "T_Word(511)", "C_Word(511)", "E_Word(9)"];
			s_32bit =["X_Word(63)",  "Y_Word(63)", "SR_Word(2047)","D_Word(29999)",  "T_Word(511)", "C_Word(511)", "E_Word(9)", "HC_DWord(255)"];
		}
		else {
			s_bit =["C(255)","T(255)","S(1023)","M(4095)","Y(571)","X(571)"];
			s_16bit =["D(11999)",  "CV(199)", "TV(255)"];
			s_32bit =["D(11999)", "CV2(200~255)", "CV(199)",  "TV(255)"];
		}
	}
	else if(devtype=="22"||devtype=="23") {
		s_bit =["M(0-7999)","X0(0-77)","Y0(0-77)","S(0-1023)", "SM(0-2048)", "T(0-575)", "C(0-575)",
			"ET(0-31)", "SEM(0-31)", "HM(0-959)", "HS(0-127)", "HT(0-95)", "HC(0-95)", "HSC(0-31)", 
			"X10000(0-77)","X10100(0-77)","X10200(0-77)","X10300(0-77)","X10400(0-77)","X10500(0-77)",
			"X10600(0-77)","X10700(0-77)","X11000(0-77)","X11100(0-77)","X20000(0-77)","X20100(0-77)",
			"X30000(0-77)",
			"Y10000(0-77)","Y10100(0-77)","Y10200(0-77)","Y10300(0-77)","Y10400(0-77)","Y10500(0-77)",
			"Y10600(0-77)","Y10700(0-77)","Y11000(0-77)","Y11100(0-77)","Y20000(0-77)","Y20100(0-77)",
			"Y30000(0-77)"];

		s_16bit =["D(0-7999)","ID(0-99)","QD(0-99)","SD(0-2047)","TD(0-575)","CD(0-575)","ETD(0-31)","HD(0-999)",
			"HSD(0-499)","HTD(0-95)","HCD(0-95)","HSCD(0-31)","FD(0-5119)","SFD(0-1999)","FS(0-47)",
			"ID10000(0-99)","ID10100(0-99)","ID10200(0-99)","ID10300(0-99)","ID10400(0-99)","ID10500(0-99)",
			"ID10600(0-99)","ID10700(0-99)","ID10800(0-99)","ID10900(0-99)","ID20000(0-99)","ID20100(0-99)",
			"ID30000(0-99)",
			"QD10000(0-99)","QD10100(0-99)","QD10200(0-99)","QD10300(0-99)","QD10400(0-99)","QD10500(0-99)",
			"QD10600(0-99)","QD10700(0-99)","QD10800(0-99)","QD10900(0-99)","QD20000(0-99)","QD20100(0-99)",
			"QD30000(0-99)"];
		s_32bit = s_16bit;
	}
	else if(devtype=="24"||devtype=="25") {
		s_bit =["M", "X", "Y", "S", "M_", "T", "C"];
		s_16bit =["D", "TD", "CD", "D_", "FD", "FD_", "ED"];
		s_32bit = s_16bit;
	}
	else if(devtype=="26"||devtype=="27") {
		s_bit =["X", "Y", "M", "T", "C", "SM", "S"];
		s_16bit =["CR", "AI", "AQ", "V", "TV", "CV", "SV"];
		s_32bit = s_16bit;
	}
	else if(devtype=="42"||devtype==PLC_TYPE_OMRON_CJ_CS_TCP) {
		s_bit =["A_Bit(959.F)","D_Bit(32767.F)","W_Bit(511.F)","H_Bit(511.F)","CIO_Bit(6143.F)","C_Bit(4095)"
			,"T_Bit(4095)","TK_Bit(31)","E0_Bit(32767.F)","E1_Bit(32767.F)","E2_Bit(32767.F)","E3_Bit(32767.F)","E4_Bit(32767.F)",
			"E5_Bit(32767.F)","E6_Bit(32767.F)","E7_Bit(32767.F)","E8_Bit(32767.F)","E9_Bit(32767.F)","EA_Bit(32767.F)","EB_Bit(32767.F)",
			"EC_Bit(32767.F)","ED_Bit(32767.F)","EE_Bit(32767.F)","EF_Bit(32767.F)","E10_Bit(32767.F)","E11_Bit(32767.F)"
			,"E12_Bit(32767.F)","E13_Bit(32767.F)","E14_Bit(32767.F)","E15_Bit(32767.F)","E16_Bit(32767.F)","E17_Bit(32767.F)","E18_Bit(32767.F)"];
		s_16bit =["A(959)",  "D(32767)", "W(511)", "H(511)", "CIO(6143)", "C(4095)", "T(4095)", "TK(31)", "E0(32767)", "E1(32767)"
			, "E2(32767)", "E3(32767)", "E4(32767)", "E5(32767)", "E6(32767)", "E7(32767)", "E8(32767)", "E9(32767)", "EA(32767)", "EB(32767)"
			, "EC(32767)", "ED(32767)", "EE(32767)", "EF(32767)", "E10(32767)", "E11(32767)", "E12(32767)", "E13(32767)", "E14(32767)", "E15(32767)"
			, "E16(32767)", "E17(32767)", "E18(32767)", "DR(15)"];
		s_32bit =["A(959)",  "D(32767)", "W(511)", "H(511)", "CIO(6143)", "C(4095)", "T(4095)", "TK(31)", "E0(32767)", "E1(32767)"
			, "E2(32767)", "E3(32767)", "E4(32767)", "E5(32767)", "E6(32767)", "E7(32767)", "E8(32767)", "E9(32767)", "EA(32767)", "EB(32767)"
			, "EC(32767)", "ED(32767)", "EE(32767)", "EF(32767)", "E10(32767)", "E11(32767)", "E12(32767)", "E13(32767)", "E14(32767)", "E15(32767)"
			, "E16(32767)", "E17(32767)", "E18(32767)", "DR(15)", "IR(15)"];
	}else if(devtype=="43"){
		s_bit =["A_Bit(959.F)","D_Bit(32767.F)","CIO_Bit(2555.F)","C_Bit(2047)","T_Bit(2407)","E0_Bit(32767.F)"
			,"E1_Bit(32767.F)","E2_Bit(32767.F)","E3_Bit(32767.F)","E4_Bit(32767.F)","E5_Bit(32767.F)","E6_Bit(32767.F)","E7_Bit(32767.F)"];
		s_16bit =["A(959)",  "D(32767)", "CIO(2555)", "CNT(2047)", "TIM(2047)", "E0(32767)", "E1(32767)", "E2(32767)", "E3(32767)"
			, "E4(32767)", "E5(32767)", "E6(32767)", "E7(32767)"];
		s_32bit =["A(959)",  "D(32767)", "CIO(2555)", "CNT(2047)", "TIM(2047)", "E0(32767)", "E1(32767)", "E2(32767)", "E3(32767)"
			, "E4(32767)", "E5(32767)", "E6(32767)", "E7(32767)"];
	}else if(devtype==PLC_TYPE_FATEK){
		s_bit =["X(9999)","Y(9999)","M(9999)","S(9999)","T(9999)","C(9999)"];
		s_16bit =["WX(9984)","WY(9984)","WM(9984)","WS(9984)","WT(9984)","WC(9984)","RT(9999)","TC(9999)","R(65535)","D(65535)","F(65535)"];
		s_32bit =["DWX(9968)","DWY(9968)","DWM(9968)","DWS(9968)","DWT(9968)","DWC(9968)","DRT(9999)","DTC(9998)","DR(9998)","DD(9998)","DF(65534)"];
	}else if(devtype==PLC_IEC_101_MASTER||devtype==PLC_IEC_104_MASTER){
		s_bit =["Singlepoint","SingleCmdExecute/SBO","Doublepoint","DoubleCmdExecute/SBO"];
		s_16bit =["AI_16bit"];
		s_32bit =["AI_32bit"];
	}
	else if(devtype==PLC_TYPE_DNP3){
		s_bit =["BinaryInput","BinaryOutput"];
		s_16bit =["AI_16bit", "AO_16bit"];
		s_32bit =["AI_32bit", "AI_float","AO_32bit", "AO_float"];
	}
	else if(devtype==PLC_TYPE_INVANCE_H1UH2U_RTU||devtype==PLC_TYPE_INVANCE_H1UH2U_TCP) {
		s_bit = ["M(0~3071)","M(8000~8255)","S(0~999)","T(0~255)","C(0~255)","X(0~255)","Y(0~255)"];
		s_16bit = ["D(0~8255)",  "T(0~255)", "C(0~199)"];
		s_32bit =["C(200~255)"];
	}
	else if(devtype==PLC_TYPE_INVANCE_H3U_RTU||devtype==PLC_TYPE_INVANCE_H3U_TCP) {
		s_bit = ["M(0~7679)","M(8000~8511)","SM(0~1023)","S(0~4095)","T(0~511)","C(0~255)","X(0~377)","Y(0~377)"];
		s_16bit = ["D(0~8511)", "SD(0~1023)", "R(0~32767)", "T(0~511)","C(0~199)"];
		s_32bit =["C(200~255)"];
	}
	else if(devtype==PLC_TYPE_INVANCE_H5U_RTU||devtype==PLC_TYPE_INVANCE_H5U_TCP) {
		s_bit = ["M(0~7999)","B(0~32767)","S(0~4095)","X(0~1777)","Y(0~1777)"];
		s_16bit = ["D(0~7999)","R(0~32767)"];
		s_32bit =["D(0~7999)","R(0~32767)"];
	}
	else if(devtype==PLC_TYPE_PANASONIC_FPX||devtype==PLC_TYPE_PANASONIC_FPX_ETH) {
		if(devtype==PLC_TYPE_PANASONIC_FPX) {
			s_bit =["Y(9999.F)","R(9999.F)","X(9999.F)","L(9999.F)","T(9999)","C(9999)"];
			s_16bit =["DT(99999)",  "LD(99999)", "FL(99999)", "SV(9999)", "EV(65535)", "WX(32767)", "WY(32767)", "WR(32767)", "WL(32767)"];
		}
		else {
			s_bit =["Y(109.F)","R(255.F)","X(109.F)","L(127.F)","T(1023)","C(1023)"];
			s_16bit =["DT(9999)",  "LD(255)", "FL(9999)", "SV(1023)", "EV(1023)", "WX(109)", "WY(109)", "WR(255)", "WL(127)"];
		}
		s_32bit = s_16bit;
	}
	else if(devtype==PLC_TYPE_KEWEI_LP_MDBSRTU||devtype==PLC_TYPE_KEWEI_LP) {
		if(devtype==PLC_TYPE_KEWEI_LP_MDBSRTU) {
			s_bit =["M(1535)","X(377)","Y(377)","S(999)","SM(8000~8255)","TC(255)","CC(255)","TS(255)","CS(255)"];
			s_16bit =["D(7999)",  "SD(8000~8255)", "TN(255)", "CN(255)", "TN2(200~255)"];
		}
		else {
			s_bit =["None"];
			s_16bit =["D(7999)"];
		}
		s_32bit = s_16bit;
	}
}

function misc_plc_regtyp_change(devtype, selvl, datalen,usecom, curval)
{
	if(devtype=="0"||devtype=="12") {
		return;
	}
	if(devtype=="15"||devtype=="16") {
		if((datalen==1)&&(usecom==1)) {
			var i=0;
			for(i;i<s_bit.length;i++) {
				var myopt=document.createElement("OPTION");
				myopt.value=i+1;
				myopt.text=s_bit[i];
				if(curval==myopt.value) {
					myopt.selected="selected";
				}
				selvl.add(myopt);
			}
			
		}else {
			var myopt=document.createElement("OPTION");
			myopt.value="1";
			myopt.text="%M";
			if(curval == "1")
				myopt.selected="selected";
			selvl.add(myopt);
		}
		return 1;
	}
	if(devtype=="18"||devtype=="19"||devtype=="20"||devtype=="21") {
		if(datalen==1) {
			var i=0;
			for(i;i<s_bit.length;i++) {
				var myopt=document.createElement("OPTION");
				myopt.value=i+1;
				myopt.text=s_bit[i];
				if(curval==myopt.value) {
					myopt.selected="selected";
				}
				selvl.add(myopt);
			}

			
		}else if(datalen==2) {
			var i=s_bit.length;
			for(i;i<s_16bit.length+s_bit.length;i++) {
				var myopt=document.createElement("OPTION");
				myopt.value=i+2;
				myopt.text=s_16bit[i-s_bit.length];
				if(curval==myopt.value) {
					myopt.selected="selected";
				}
				selvl.add(myopt);
			}
		}
		else {
			var i=s_bit.length;
			for(i;i<s_32bit.length+s_bit.length;i++) {
				var myopt=document.createElement("OPTION");
				myopt.value=i+2;
				myopt.text=s_32bit[i-s_bit.length];
				if(curval==myopt.value) {
					myopt.selected="selected";
				}
				selvl.add(myopt);
			}
		}
		return 1;
	}


	return 0;
}

function skip_other_plc(devtyp)
{
	if(devtyp=="0"||devtyp=="12"||devtyp==PLC_TYPE_CJT188||devtyp==PLC_TYPE_MODBUS_ASCII
		||devtyp==PLC_TYPE_BACNET||devtyp==PLC_TYPE_ROCKWELL_MIRCOLOGIX) {
		return 1;
	}
	return 0;
}

function batch_add_datatype_change(chn, devtyp,curval)
{
	console.log("chn=%s, devtyp=%d", chn, devtyp);
	var usecom = 0;
    	if(chn=="1"||chn=="2"||chn=="3"||chn=="4"||chn=="5")
    	{
		usecom =1;
    	}else {
    		usecom =0;
    	}

	if(skip_other_plc(devtyp)) return;

	var regtyp=get_reg_type(devtyp, "0");

	var i=0;
	console.log("regtyp:%s", regtyp);

    	if(regtyp=="None") {
		return;
    	}
    	var selvl = document.getElementById(regtyp);
    	var idxval = document.getElementById("datatype00").value;
	get_reg_str(devtyp, usecom);
	console.log("idxval:%s", idxval);
	selvl.options.length = 0;
	var datalen = get_data_length(idxval);
	console.log("len:%d", datalen);
	if(misc_plc_regtyp_change(devtyp, selvl, datalen,usecom,curval)) {
		return;
	}
	if(datalen==1) {
		for(i;i<s_bit.length;i++) {
			var myopt=document.createElement("OPTION");
			
			myopt.value=s_bit[i];
			myopt.text=s_bit[i];
			if(curval==s_bit[i]) {
				myopt.selected="selected";
			}
			selvl.add(myopt);
		}
	}else if(datalen==2){
		for(i;i<s_16bit.length;i++) {
			var myopt=document.createElement("OPTION");
			myopt.value=s_16bit[i];
			myopt.text=s_16bit[i];
			if(curval==s_bit[i]) {
				myopt.selected="selected";
			}
			selvl.add(myopt);
		}
	}else {
		for(i;i<s_32bit.length;i++) {
			var myopt=document.createElement("OPTION");
			myopt.value=s_32bit[i];
			myopt.text=s_32bit[i];
			if(curval==s_bit[i]) {
				myopt.selected="selected";
			}
			selvl.add(myopt);
		}
	}	

}

function plc_set_default_regtyp(datatyp, devtyp,idx,usecom)
{
	if(skip_other_plc(devtyp)) return;
	
	var regtyp=get_reg_type(devtyp, idx);

	var i=0;
	
	//console.log("plc_set_default_regtyp:regtyp:%s", regtyp);
    	if(regtyp=="None") {
		return;
    	}
    	var selvl = document.getElementById(regtyp);
	if(selvl==null)	return;
	var curval = document.getElementById(regtyp).value;
    	var idxval = document.getElementById(datatyp).value;
	console.log("plc_set_default_regtyp:idxval:%s, curval:%s", idxval, curval);
	get_reg_str(devtyp, usecom);
	
	selvl.options.length = 0;
	var datalen = get_data_length(idxval);
	console.log("len:%d", datalen);
	if(misc_plc_regtyp_change(devtyp, selvl, datalen,usecom, curval)) {
		return;
	}
	if(datalen==1) {
		for(i;i<s_bit.length;i++) {
			var myopt=document.createElement("OPTION");
			
			myopt.value=s_bit[i];
			myopt.text=s_bit[i];
			if(curval==s_bit[i]) {
				myopt.selected="selected";
			}
			selvl.add(myopt);
		}
	}else if(datalen==2){
		for(i;i<s_16bit.length;i++) {
			var myopt=document.createElement("OPTION");
			myopt.value=s_16bit[i];
			myopt.text=s_16bit[i];
			if(curval==s_16bit[i]) {
				myopt.selected="selected";
			}
			selvl.add(myopt);
		}
	}else {
		for(i;i<s_32bit.length;i++) {
			var myopt=document.createElement("OPTION");
			myopt.value=s_32bit[i];
			myopt.text=s_32bit[i];
			if(curval==s_32bit[i]) {
				myopt.selected="selected";
			}
			selvl.add(myopt);
		}
	}	

}


function plc_set_default_datatype(datatyp,devtyp)
{

	var datastr = ["","","","","","","","","","","","","","","","INT64",""];
	datastr[0]=smtgw.bit;
	datastr[1]=smtgw.bytes;
	datastr[2]=smtgw.int16;
	datastr[3]=smtgw.uint16;
	datastr[4]=smtgw.int32;
	datastr[5]=smtgw.uint32;
	datastr[6]=smtgw.flt;
	datastr[7]=smtgw.str;
	datastr[8]=smtgw.int16bcd;
	datastr[9]=smtgw.uint32bcd;
	datastr[10]=smtgw.bit1616;
	datastr[11]=smtgw.bit1632;
	datastr[12]=smtgw.bit162;
	datastr[13]=smtgw.bit322;
	datastr[14]=smtgw.flt64;
	datastr[16]=smtgw.charstr;

	if(devtyp==PLC_TYPE_BACNET||devtyp==PLC_TYPE_ROCKWELL_MIRCOLOGIX) {
		;
	}
	else {
		if(skip_other_plc(devtyp)) return;
	}
	var selvl = document.getElementById(datatyp);
	if(selvl==null)	return;
    	var idxval = document.getElementById(datatyp).value;
	console.log("plc_set_default_datatype: curval:%s", idxval);
	
	selvl.options.length = 0;
	var i=0;
	for(i;i<datastr.length;i++) {
		  var myopt=document.createElement("OPTION");
			var v = i+"";
			myopt.value=v;
			myopt.text=datastr[i];
			if(idxval==v) {
				myopt.selected="selected";
			}
			selvl.add(myopt);
	}
	
}



