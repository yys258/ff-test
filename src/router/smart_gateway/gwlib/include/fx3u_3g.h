#ifndef FX_3U_3G_H
#define FX_3U_3G_H

#define  STX	0x02
#define  ETX	0x03
#define  ACK	0x06

typedef enum{
	//bit
	FX3U_S=0,
	FX3U_D_bit,
	FX3U_SM,
	FX3U_C_bit,
	FX3U_T_bit,
	FX3U_M,
	FX3U_Y,
	FX3U_X,

	//16bit
	FX3U_R,
	FX3U_SD,
	FX3U_D_word,
	FX3U_C_word,
	FX3U_T_word,

	//32bit
	FX3U_C_dword,	
	//FX3U_R
	//FX3U_SD
	//FX3U_D_word
	//FX3U_C_word
	//FX3U_T_word
	FX3U_MAX,
}FX3U_TYPE;

#endif
	
