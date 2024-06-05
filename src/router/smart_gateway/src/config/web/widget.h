#ifndef WIDGET_H
#define WIDGET_H
typedef struct checkbox_s {
	unsigned char *label;
	unsigned char *nvname;
	unsigned char use_subidx;
	int (*nv_match)(char *nvname,char *value);
}s_checkbox_t;

typedef struct spaceradio_s {
	unsigned char *label;
	unsigned char *nvname;
	unsigned char *onclick;
	int (*nv_match)(char *nvname,char *value);
}s_spaceradio_t;

typedef struct input_s {
	unsigned char *label;
	unsigned char *nvname; 
	unsigned char size;
	unsigned char maxlen;
	char *(*nv_get)(char *nvname);
	int index;
	char *curval;
	unsigned char type;
	
}s_input_t;

typedef struct select_s {
	unsigned char *label;
	unsigned char *nvname;
	unsigned char options_val[512];
	unsigned char options_lab[512];
	int index;
	char *on_change;
	int (*nv_match)(char *nvname,char *value);
	char *curval;
}s_select_t;

typedef struct select_option_s {
	char *option_val;
	char *option_lab;
	char *curval;
}s_select_option_t;

#endif
