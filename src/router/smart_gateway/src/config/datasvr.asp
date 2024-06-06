<% do_smtgw_pagehead("smtgw.titl"); %>
<style type="text/css">
	.Menubox li{
	float:left;
	display:block;
	cursor:pointer;
	width:70px;
	text-align:center;
	color:#949694;
	font-weight:bold;
	}
	.Menubox li.hover{
	padding:0px;
	background:#fff;
	width:60px;
	border-left:1px solid #A8C29F;
	border-top:1px solid #A8C29F;
	border-right:1px solid #A8C29F;
	color:#0000ff;
	font-weight:bold;
	height:40px;
	line-height:27px;
	text-align:center;
	}
	.Contentbox{
	clear:both;
	margin-top:0px;
	border:1px solid #A8C29F;
	border-top:none;
	text-align:left;
	padding-top:8px;
	}

</style>

<script type="text/javascript">
	//<![CDATA[

var chn_g= "<% nvram_get("chn"); %>";
var datasvrchn_g= "<% nvram_get("datasvrchn"); %>";
var taskchn_g= "<% nvram_get_svrchn("taskchn"); %>";

var centercnt = <% datasvrcnt(); %>;

function ftpsvr_enable(obj, state)
{
	if(obj!=null) {
		show_layer_ext(obj, 'id_ftpsvr', state);
	}
	
}

function data_report_enable(obj, state)
{
	if(obj!=null) {
		show_layer_ext(obj, 'id_mqtt_rpt', state);
	}
}

function main_svr_address_enable(obj, state)
{
	show_layer_ext(obj, 'id_main_svr', state);
	
}
function bkup_svr_address_enable(obj, state)
{
	show_layer_ext(obj, 'id_bkup_svr', state);
	
}

function mqtt_topic_add_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "mqtt_topic_add";
	F.datasvrchn.value = datasvrchn_g;
	F.submit();
}

function mqtt_topic_del_submit(F, I)
{	
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "mqtt_topic_del";
	F.del_value.value=I;
	F.datasvrchn.value = datasvrchn_g;
	F.submit();
}


function stationcfg_enable(obj, state)
{
	show_layer_ext(obj, 'id_station_cfg', state);
	
}


function sw_proc()
{
	main_svr_address_enable(document.centercfg.main_center_server_enble, <% nvram_else_match_svrchn("main_center_server_enble", "0", "0", "1"); %> == 1);
	bkup_svr_address_enable(document.centercfg.back_center_server_enble, <% nvram_else_match_svrchn("back_center_server_enble", "0", "0", "1"); %> == 1);
	stationcfg_enable(document.centercfg.stationcfg_en, <% nvram_else_match("stationcfg_en", "0", "0", "1"); %> == 1);
	
}

function mqtt_match(trnspro)
{
	if(trnspro=="8"||trnspro=="10"||trnspro=="15"||trnspro=="23"||trnspro=="21"
		||trnspro=="25"||trnspro=="26"||trnspro=="29"||trnspro=="36"||trnspro=="37"
		||trnspro=="39"||trnspro=="31"||trnspro=="40"||trnspro=="41"||trnspro=="43"
		||trnspro=="44"||trnspro=="45"||trnspro=="46"||trnspro=="47"||trnspro=="48"
		||trnspro=="49"||trnspro=="50"||trnspro=="51"||trnspro=="52"||trnspro=="53"
		||trnspro=="100"||trnspro=="101"||trnspro=="58"||trnspro=="59"||trnspro=="61"
		||trnspro=="62"||trnspro=="63"||trnspro=="64"||trnspro=="65"||trnspro=="66"
		||trnspro=="67"||trnspro=="68"||trnspro=="69"||trnspro=="70"||trnspro=="71"
		||trnspro=="72"||trnspro=="74"||trnspro=="105"||trnspro=="106"||trnspro=="108"
		||trnspro=="109"||trnspro=="110"||trnspro=="111"||trnspro=="112"
		)
	{
		return true;
	}
	else {
		<% ifndef("FF2820220530I7RW", "/*"); %> 
		if(trnspro=="2")
			return true;
		else
		<% ifndef("FF2820220530I7RW", "*/"); %> 
		return false;
	}
}

function to_submit(F) {
	F.save_button.value = sbutton.saving;
	F.submit_type.value = "centercfg_save";
	F.chn.value = chn_g;
	if(F.datasvrchn!=null)
		F.datasvrchn.value = datasvrchn_g;
	if(F.taskchn!=null)
		F.taskchn.value = taskchn_g;
	apply(F);
}
function to_apply(F) {
	F.save_button.value = sbutton.saving;
	F.submit_type.value = "centercfg_save";
	F.chn.value = chn_g;
	if(F.datasvrchn!=null)
		F.datasvrchn.value = datasvrchn_g;
	if(F.taskchn!=null)
		F.taskchn.value = taskchn_g;
	applytake(F);
}
function to_reboot(F) {
	F.action.value="Reboot";
	apply(F);
}
var update;

addEvent(window, "load", function() {
	smtgw_enable(document.centercfg.smtgw_en, <% nvram_else_match("smtgw_en", "0", "0", "1"); %> == 1);

	DatasvrSetTab('datasvrone',"<% nvram_get("datasvrchn"); %>",centercnt);
	var trnspro = document.centercfg.trnspro.value;
	if(mqtt_match(trnspro)) {
		if(trnspro=="23"||trnspro=="10"||trnspro=="110") 
		{
		
			show_sn_change("<% nvram_get_svrchn("usesn"); %>");
<% ifndef("FF62533000172974", "/*"); %>      		
       			svr_link_check_enable_v25(document.centercfg.svrchk, <% nvram_else_match_svrchn("svrchk", "0", "0", "1"); %> == 1);
<% ifndef("FF62533000172974", "*/"); %>
		}
			
<% ifndef("FF8920211022V0OX", "/*"); %>   
		if(trnspro=="10") 
		{	
       		device_status_enable_v25(document.centercfg.svrchk, <% nvram_else_match_svrchn("device_status_en", "0", "0", "1"); %> == 1);
		}
<% ifndef("FF8920211022V0OX", "*/"); %>
		datastore_enable_v25(document.centercfg.datastore, <% nvram_else_match_svrchn("datastore", "0", "0", "1"); %> == 1);
		
 <% ifndef("SQLITE_HISTORY_DATA", "/*"); %>      		
       	clear_datastore_enable_v25(document.centercfg.clear_data, <% nvram_else_match_svrchn("clear_data", "0", "0", "1"); %> == 1);
<% ifndef("SQLITE_HISTORY_DATA", "*/"); %>
 <% ifndef("FF4020220713DNWO", "/*"); %>    	
       	time_id_enable_v25(document.centercfg.time_id_en, <% nvram_else_match_svrchn("time_id_en", "0", "0", "1"); %> == 1);
		sn_id_enable_v25(document.centercfg.sn_id_en, <% nvram_else_match_svrchn("sn_id_en", "0", "0", "1"); %> == 1);
		clint_id_enable_v25(document.centercfg.clint_id_en, <% nvram_else_match_svrchn("clint_id_en", "0", "0", "1"); %> == 1);
		content_id_enable_v25(document.centercfg.content_id_en, <% nvram_else_match_svrchn("content_id_en", "0", "0", "1"); %> == 1);
		timedown_id_enable_v25(document.centercfg.timedown_id_en, <% nvram_else_match_svrchn("timedown_id_en", "0", "0", "1"); %> == 1);
		sndown_id_enable_v25(document.centercfg.sndown_id_en, <% nvram_else_match_svrchn("sndown_id_en", "0", "0", "1"); %> == 1);
		clintdown_id_enable_v25(document.centercfg.clintdown_id_en, <% nvram_else_match_svrchn("clintdown_id_en", "0", "0", "1"); %> == 1);
		slavedown_id_enable_v25(document.centercfg.slave_id_en, <% nvram_else_match_svrchn("slave_id_en", "0", "0", "1"); %> == 1);
		datadown_id_enable_v25(document.centercfg.datadown_id_en, <% nvram_else_match_svrchn("datadown_id_en", "0", "0", "1"); %> == 1);
		valuedown_id_enable_v25(document.centercfg.valuedown_id_en, <% nvram_else_match_svrchn("valuedown_id_en", "0", "0", "1"); %> == 1);
<% ifndef("FF4020220713DNWO", "*/"); %>

		mqtt_tls_enable_v25(document.centercfg.mqtt_enc, <% nvram_else_match_svrchn("mqtt_enc", "0", "0", "1"); %> == 1);
		vl = "<% nvram_get_svrchn("sslmode"); %>";
       		show_sslmode_change(vl);
       		show_sslmode_change_v25(vl);

		data_report_enable(document.centercfg.rpt_en, <% nvram_else_match_svrchn("rpt_en", "0", "0", "1"); %> == 1);
		if(trnspro=="61") 
       			ftpsvr_enable(document.centercfg.ftpsvr_en, <% nvram_else_match_svrchn("ftpsvr_en", "0", "0", "1"); %> == 1);
	}
<% ifndef("FF2220220408RFBP", "/*"); %> 
	if(trnspro=="69")
	{
		mqtt_dynreg_enable_v25(document.centercfg.dynreg, <% nvram_else_match_svrchn("dynreg", "0", "0", "1"); %> == 1);
	}
<% ifndef("FF2220220408RFBP", "*/"); %> 
<% ifndef("FF62511000835C60", "/*"); %>
	if(trnspro=="5"||trnspro=="45"||trnspro=="106")
	{
		TaskSetTab('taskone', <% nvram_get_svrchn("taskchn"); %>);
		task_cfg_enable_v25(document.centercfg.taskchn_en, <% nvram_else_match_taskchn("taskchn_en", "0", "0", "1"); %> == 1);
	}
<% ifndef("FF62511000835C60", "*/"); %>
	if(trnspro=="8" || trnspro=="43" || trnspro=="69") 
	{
		vl = "<% nvram_get_svrchn("connect_type"); %>";
		show_connect_type(vl);
		custom_topic_enable(document.centercfg.ali_custom_topic, <% nvram_else_match_svrchn("ali_custom_topic", "0", "0", "1"); %> == 1);
	}

    if(trnspro=="2") 
    {
        datastore_enable_v25(document.centercfg.datastore, <% nvram_else_match_svrchn("datastore", "0", "0", "1"); %> == 1);
    }
<<<<<<< HEAD

=======
<% ifndef("FF3720200421ESEJ_R100", "*/"); %>
<% ifndef("FF59202101221IBC", "/*"); %>
    if(trnspro=="2") 
    {
        datastore_enable_v25(document.centercfg.datastore, <% nvram_else_match_svrchn("datastore", "0", "0", "1"); %> == 1);
    }
<% ifndef("FF59202101221IBC", "*/"); %>
>>>>>>> 8c2f9e1... 增加对接JetLinks平台配置参数跟调用上下行接口代码
	
	<% ifndef("THREE_ELEMENTS", "/*"); %>
        if(trnspro=="8") 
        {
                vl = "<% nvram_get_svrchn("ali_connect_type"); %>";
                show_ali_connect_type(vl);
                num = "<% nvram_get_svrchn("mqtt_region"); %>";
                show_ali_region_select(num);
        }
        <% ifndef("THREE_ELEMENTS", "*/"); %>
	<% ifndef("FF6253300011388E", "/*"); %>
	if(trnspro=="31") 
	{
		vl = "<% nvram_get_svrchn("connect_type"); %>";
		show_connect_type(vl);
	}
	<% ifndef("FF6253300011388E", "*/"); %>
    if(trnspro=="4"||trnspro=="11"||trnspro=="20"||trnspro=="16"||trnspro=="58") {
        //mdbs rtu2tcp, dlt645->mdbstcp, p104
        vl = "<% nvram_get_svrchn("wkmode"); %>";
        show_wkmode_change_v25(vl);
        if(trnspro=="58"){
            datastore_enable_v25(document.centercfg.datastore, <% nvram_else_match_svrchn("datastore", "0", "0", "1"); %> == 1);
            show_clear_data_v25("<% nvram_get_svrchn("store_mode"); %>");
        }
    }
       if(trnspro=="17"||trnspro=="46") 
	{
       	ShowTrnsMode_V25("<% nvram_get_svrchn("trnsmode"); %>");
       }
       if(trnspro=="20") 
	{
		//modbusTCP
		show_layer_ext(document.centercfg.custom_pkg_en, 'id_custom_pkg', <% nvram_else_match_svrchn("custom_pkg_en", "0", "0", "1"); %> == 1);
		
       }
<% ifndef("FF1220210311EDSU", "/*"); %>
	if(trnspro=="2") 
	{
		datastore_enable_v25(document.centercfg.datastore, <% nvram_else_match_svrchn("datastore", "0", "0", "1"); %> == 1);
		show_store_size_v25("<% nvram_get_svrchn("store_mode"); %>");
		clear_datastore_v25(document.centercfg.datastore, <% nvram_else_match_svrchn("datastore", "0", "0", "1"); %> == 1);
	}
<% ifndef("FF1220210311EDSU", "*/"); %>
<% ifndef("FF62533000233ACD", "/*"); %>
	if(trnspro=="47")
	{
		vl = "<% nvram_get_svrchn("mdbsnum"); %>";
		show_mdbs_devID_change(vl);
	}
<% ifndef("FF62533000233ACD", "*/"); %>
<% ifndef("MQTT_ONENET", "/*"); %>
	if(trnspro=="43")
	{
		registtype_v25(document.centercfg.registtype, <% nvram_else_match_svrchn("registtype", "1", "0", "1"); %> == 1);
	}
<% ifndef("MQTT_ONENET", "*/"); %>
	if(trnspro=="59") {
		sw_proc();
	}
	update = new StatusbarUpdate();
	update.start();
	
});

	
addEvent(window, "unload", function() {
	update.stop();

});
	
//]]>
</script>
</head>

<body class="gui">
<div>
		<% showad(); %>
		<div id="wrapper">
			<div id="content">
			
				<% ifndef_list("HTTPD_NEW", "<!--"); %>
				<div id="header">
					<% do_menu("datasvr.asp","datasvr.asp"); %>
				</div>
				<% ifndef_list("HTTPD_NEW", "-->"); %>

				<% ifndef_list("FF62511000823060 FF2120210617X1RW", "<!--"); %>
                    <div id="header">
                    <div id="logo"><h1><% show_control(); %></h1></div>
                    <div id="line"></div>
                    </div>
                    <% do_menu("datasvr.asp","datasvr.asp"); %>
                <% ifndef_list("FF62511000823060 FF2120210617X1RW", "-->"); %>

				<% ifdef_list("HTTPD_NEW FF62511000823060 FF2120210617X1RW", "<!--"); %>
					<div id="header">
					<div id="logo"><h1><% show_control(); %></h1></div>
					<div id="line"></div>
					</div>
					<% do_menu("Serial_App.asp","datasvr.asp"); %>
				<% ifdef_list("HTTPD_NEW FF62511000823060 FF2120210617X1RW", "-->"); %>
		
				<div id="main">
					<div id="contents">
						<form name="centercfg" action="apply.cgi" method="post" >
							<input type="hidden" name="submit_button" value="datasvr" />
							<input type="hidden" name="action" value="Apply" />
							<input type="hidden" name="change_action" />
							<input type="hidden" name="submit_type" />
							<input type="hidden" name="del_value" />
							<input type="hidden" name="chn" />
							<input type="hidden" name="datasvrchn" />
							<input type="hidden" name="partial_pa" />
							<input type="hidden" name="taskchn" />
							<fieldset>
								<legend><% tran("bmenu.datasvr"); %></legend>
								<div class="setting">
									<div class="label"><% tran("bmenu.datasvr"); %></div>
									<input class="spaceradio" type="radio" value="1" name="smtgw_en" <% nvram_checked("smtgw_en","1"); %> onclick="smtgw_enable(this, true)" /><% tran("share.enable"); %>&nbsp;
									<input class="spaceradio" type="radio" value="0" name="smtgw_en" <% nvram_checked("smtgw_en","0"); %> onclick="smtgw_enable(this, false)" /><% tran("share.disable"); %>
								</div>
							</fieldset>

								<div id="smtgw_id">
									<% show_sw_delog_config(); %>
									
									<div class= "setting">
									<div class = "label"><% tran("smtgw.centercnt"); %></div>
									 <select name="centercnt" onchange="datasvr_centercnt_change(this.form.centercnt.selectedIndex,this.form)">
							                            <script type="text/javascript">
							                            //<![CDATA[

							                            <% show_center_options(); %>
							                            
							                            //]]>
							                            </script>
							                  </select>
								       </div>
								       
								       
								       <fieldset>
								       <legend><% tran("bmenu.datasvr"); %></legend>
									<div class="Menubox">
										<ul>
										<% show_datasvr_menubox_tab(); %>
										</ul>
									</div>
									</fieldset>

									<fieldset>

									<% show_center_svr_enable(); %>
									<% show_trns_proto_cfg(); %>
		       							<% show_trns_proto_subcfg(); %>
									<div class= "setting">
									<div class = "label"><% tran("smtgw.proto"); %></div>
									 <select name="trnspro" onchange="svr_trnspro_change(this.form.trnspro.selectedIndex,this.form)">
							                            <script type="text/javascript">
							                            //<![CDATA[
							                            <% show_trns_proto(); %>
							                            //]]>
							                            </script>
							                  </select>
								      </div>
								      <% show_various_trnsproto_cfg(); %>
									</fieldset>
								</div><!--id="smtgw_id"-->
								
							
							</br>
							</br>
						  	<div class="submitFooter">
						  		<script type="text/javascript">
						  		//<![CDATA[
						  		submitFooterButton(1,1,1);
						  		//]]>
						  		</script>
						  	</div>
							<br />
						</form>
					</div>
				</div>
				
				<div id="helpContainer">
					<div id="help">
						<div><h2>Help</h2></div>
						<dl>
							<dt class="term"><% tran("smtgw.portid"); %>: </dt>
							<dd class="definition"><% tran("smtgw.portidh"); %></dd>
							<dt class="term"><% tran("smtgw.acq_intv"); %>: </dt>
							<dd class="definition"><% tran("smtgw.acq_intvh"); %></dd>
							<% show_ff_mqtt_topic_help(); %>
							
						</dl>
						<br/>
						
					</div>
					
				</div>
				<% ifdef_list("HTTPD_NEW", "<!--"); %>
					<div id="floatKiller"></div>
					<div id="statusInfo">
					<div class="info"><% tran("share.firmware"); %>: 
					<script type="text/javascript">
					//<![CDATA[
					document.write("<% get_firmware_version(); %>");
					//]]>
					</script>
					</div>
					<div class="info"><% tran("share.time"); %>:  <span id="uptime"><% get_uptime(); %></span></div>
					<div class="info">WAN<span id="ipinfo"><% show_wanipinfo(); %></span></div>
					</div>
				<% ifdef_list("HTTPD_NEW", "-->"); %>
			</div>
		</div>
</div>
</body>
</html>
