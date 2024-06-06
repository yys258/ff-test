
function smtgw_valid_name(I, M, flag) {
   // isascii(I, M);
    var bbb = I.value.replace(/^\s*/, "");
    var ccc = bbb.replace(/\s*$/, "");
    I.value = ccc;
    if (flag & SPACE_NO) {
        check_space(I, M)
    }
}

function smtgw_is_hexval(I)
{
	 var regPos = /^[A-Fa-f0-9.]{1,20}$/;
	if(regPos.test(I.value)) {
		return true;
	}
	else {
		alert(errmsg.err31);
		I.value = "0";
		return false;
	}
}

function smtgw_is_hexval_2(I)
{
	 var regPos = /^[A-Fa-f0-9]{1,20}$/;
	if(regPos.test(I.value)) {
		return true;
	}
	else {
		alert(errmsg.err31);
		I.value = "0";
		return false;
	}
}


function smtgw_is_number(I, M) {
    var regPos = /^\d+(\.\d+)?$/; //·Ç¸º¸¡µãÊý
    var regNeg = /^(-(([0-9]+\.[0-9]*[1-9][0-9]*)|([0-9]*[1-9][0-9]*\.[0-9]+)|([0-9]*[1-9][0-9]*)))$/; //¸º¸¡µãÊý
    if(regPos.test(I.value) || regNeg.test(I.value)) {
		return true;
	} else {
		alert(M+errmsg.err31);
		I.value = "0";
		return false;
	}
 }
 
 function smtgw_is_uint(I, M) {
    var regPos = /^[0-9]*[0-9][0-9]*$/;
    if(regPos.test(I.value)) {
		return true;
	} else {
		alert(M+errmsg.err31);
		I.value = "0";
		return false;
	}
 }
	
function smtgw_enable(obj, state)
{
	show_layer_ext(obj, 'smtgw_id', state);
}

function mqtt_tls_enable(num, state)
{
	var F;
	if(num=="10") 
	{
		F = document.centercfg.mqtt_enc;
		show_layer_ext(F, 'id_mqtt_tls', state);
	}
	else if(num=="26") 
	{
		F = document.centercfg.public_mqtt_enc;
		show_layer_ext(F, 'id_public_mqtt_tls', state);
	}
}

function mqtt_tls_enable_v25(obj, state)
{
	show_layer_ext(obj, 'id_mqtt_tls', state);
}
function mqtt_dynreg_enable_v25(obj, state)
{
	show_layer_ext(obj, 'id_mqtt_dynreg', state);
}
function time_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'time_id_titl', state);
}

function sn_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'sn_id_titl', state);
}

function clint_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'clint_id_titl', state);
}

function content_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'content_id_titl', state);
}

function timedown_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'timedown_id_titl', state);
}

function sndown_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'sndown_id_titl', state);
}

function clintdown_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'clintdown_id_titl', state);
}


function slavedown_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'slavedown_id_titl', state);
}


function datadown_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'datatdown_id_titl', state);
}


function valuedown_id_enable_v25(obj, state)
{
	show_layer_ext(obj, 'valuedown_id_titl', state);
}

function datastore_enable_v25(obj, state)
{
	show_layer_ext(obj, 'id_data_store', state);
	
}
function clear_datastore_enable_v25(obj, state)
{
	show_layer_ext(obj, 'id_clear_data_store', state);
	
}
function registtype_v25(obj, state)
{
	show_layer_ext(obj, 'id_productname', state);
}

function clear_datastore_v25(obj, state)
{
	show_layer_ext(obj, 'id_clear_store', state);
}

function svr_link_check_enable_v25(obj, state)
{
	show_layer_ext(obj, 'id_svrchk', state);
}
function device_status_enable_v25(obj, state)
{
	show_layer_ext(obj, 'id_device_status_itv', state);
}

function datastore_enable(num, state)
{
	var F;
	if(num=="10") 
	{
		F = document.centercfg.datastore;
		show_layer_ext(F, 'id_data_store', state);
	}
	else if(num=="26") 
	{
		F = document.centercfg.public_datastore;
		show_layer_ext(F, 'id_public_data_store', state);
	}
}

function custom_pkg_enable_v25(obj, state)
{
	show_layer_ext(obj, 'id_custom_pkg', state);
}


function get_custom_topic() 
{
  var topic = prompt("ÇëÊäÈë0-24Î»×ÖÄ¸,Êý×Ö,ÏÂ»®Ïß»òÈÎÒâ×éºÏ","test");
  if (topic != null)
  {
    alert("Éú³ÉµÄtopicÎª/"+vl+"/FG100/user/" + topic);
  }
  else
  {
    alert("Äã°´ÁË[È¡Ïû]°´Å¥");
  }
}

function custom_topic_enable(obj, state)
{
	show_layer_ext(obj, 'id_custom_topic', state);
	
}

function show_clear_data(num, mode)
{
	var F;
	if(mode=="1") 
	{
		if(num=="10") 
		{
			F = document.centercfg.store_mode;
			show_layer_ext(F, "id_clear",  false);	
		}
		else if(num=="26")
		{
			F = document.centercfg.public_store_mode;
			show_layer_ext(F, "id_public_clear",  false);	
		}
	}
	else 
	{
		if(num=="10") 
		{
			F = document.centercfg.store_mode;
			show_layer_ext(F, "id_clear",  true);	
		}
		else if(num=="26")
		{
			F = document.centercfg.public_store_mode;
			show_layer_ext(F, "id_public_clear",  false);	
		}
	}	
}

function show_clear_data_v25(num)
{
	var F = document.centercfg.store_mode;
	if(num=="1") {
		show_layer_ext(F, "id_clear",  false);
	}else {
		show_layer_ext(F, "id_clear",  true);
	}
	
}
function show_store_size_v25(num)
{
	var F = document.centercfg.store_mode;
	if(num=="1")
	{
		show_layer_ext(F, "id_store_size",  false);
	}
	else
	{
		show_layer_ext(F, "id_store_size",  true);
	}

}
function clear_data_change_v25(num,F)
{
	var value = F.store_mode.options[num].value;
	show_clear_data_v25(value);
	
}

function plc_cfg_enable(obj, state)
{
	if(chn_g=="11") 
	{ 
		show_layer_ext(obj, 'id_plc_cfg', false);
		show_layer_ext(obj, 'id_smart_lightpole_cfg', state);
	}
	else if(chn_g=="10") 
	{ 
		show_layer_ext(obj, 'id_plc_cfg', false);
		show_layer_ext(obj, 'id_io_cfg', state);
	} 
	else 
	{
		show_layer_ext(obj, 'id_plc_cfg', state);
	}
}

function plc_cfg_enable_fg300(obj, state)
{
	if(chn_g=="6") 
	{ 
		show_layer_ext(obj, 'id_plc_cfg', false);
		show_layer_ext(obj, 'id_smart_lightpole_cfg', state);
	} 
	else 
	{
		show_layer_ext(obj, 'id_plc_cfg', state);
	}
}

function plc_cfg_enable_fgd100_v25(obj, state)
{
        console.log("chn_g=%s state=%s", chn_g,state);
        if(chn_g=="6")
        {
                show_layer_ext(obj, 'id_plc_cfg', false);
                show_layer_ext(obj, 'id_io_cfg', state);
                show_layer_ext(obj, 'id_smart_lightpole_cfg', state);
                show_layer_ext(obj, 'id_adc_cfg', false);
        }
        else if(chn_g=="7")
        {
                show_layer_ext(obj, 'id_plc_cfg', false);
                show_layer_ext(obj, 'id_io_cfg', false);
                show_layer_ext(obj, 'id_smart_lightpole_cfg', false);
                show_layer_ext(obj, 'id_adc_cfg', state);
        }
        else
        {
                show_layer_ext(obj, 'id_plc_cfg', state);
        }
}

function plc_cfg_enable_v25(obj, state)
{
	if(chn_g=="6")
	{ 
		show_layer_ext(obj, 'id_plc_cfg', false);
		show_layer_ext(obj, 'id_io_cfg', state);
		show_layer_ext(obj, 'id_smart_lightpole_cfg', state);
	} 
	else 
	{
		show_layer_ext(obj, 'id_plc_cfg', state);
	}
}

function partial__topic_save(F,p) {
	/*F.save_button.value = sbutton.saving;
	F.submit_type.value = "partial_save";
	F.partial_pa.value=p;
	F.chn.value = chn_g;
	F.submit();*/
	
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "partial_save";
	F.chn.value = chn_g;
	F.datasvrchn.value = datasvrchn_g;
	F.partial_pa.value=p;
	F.submit();
	//apply(F);
}

function group_chnid_change(selectElement,num,F)
{
	//var value = F.centercnt.options[num].value;
	//show_centercnt_change(value); 
	var selectName = selectElement.name
	var selectNameValue = selectElement.value
	partial_chnid_save(F, "group_chnid_change",selectName,selectNameValue);
	
}

function partial_chnid_save(F,p,selectName,selectNameValue) {
	/*F.save_button.value = sbutton.saving;
	F.submit_type.value = "partial_save";
	F.partial_pa.value=p;
	F.chn.value = chn_g;
	F.submit();*/
	
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "partial_group_save";
	F.chnid_name.value = selectName;
	F.chnid_value.value = selectNameValue;
	F.partial_pa.value=p;
	F.submit();
	//apply(F);
}

function group_devid_change(selectElement,num,F)
{
	//var value = F.centercnt.options[num].value;
	//show_centercnt_change(value); 
	var selectName = selectElement.name
	var selectNameValue = selectElement.value
	partial_devid_save(F, "group_devid_change",selectName,selectNameValue);
	
}

function partial_devid_save(F,p,selectName,selectNameValue) {
	/*F.save_button.value = sbutton.saving;
	F.submit_type.value = "partial_save";
	F.partial_pa.value=p;
	F.chn.value = chn_g;
	F.submit();*/
	
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "partial_group_save";
	F.devid_name.value = selectName;
	F.devid_value.value = selectNameValue;
	F.partial_pa.value=p;
	F.submit();
	//apply(F);
}

function datasvr_topiccnt_change(num,F)
{
	//var value = F.centercnt.options[num].value;
	//show_centercnt_change(value);

	partial__topic_save(F, "datasvr_topiccnt_change");
	
}
function partial_save(F,p) {
	/*F.save_button.value = sbutton.saving;
	F.submit_type.value = "partial_save";
	F.partial_pa.value=p;
	F.chn.value = chn_g;
	F.submit();*/
	
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "partial_save";
	F.chn.value = chn_g;
	if(p!="datasvr_centercnt_change") {
		if(F.datasvrchn!=null)
			F.datasvrchn.value = datasvrchn_g;
	}
	F.partial_pa.value=p;
	F.submit();
	//apply(F);
}

function show_centercnt_change(num)
{
	var F = document.centercfg.centercnt;
	var i;
	
	var trnspro = document.centercfg.trnspro.value;
	
	for(i=1;i<=5;i++) {
		var idstr="id_center"+i;
		var idstr2="ct_"+i;
		if(i<=num) {
			show_layer_ext(F, idstr,  true);
			if(i!=1) {
				if(trnspro!="10") {
					show_layer_ext(F, idstr2,  true);
				}else {
					show_layer_ext(F, idstr2,  false);
				}
			}
		}
		else {
			show_layer_ext(F, idstr,  false);
			if(i!=1)
				show_layer_ext(F, idstr2,  false);
		}
			
	}

}

function centercnt_change(num,F)
{
	var value = F.centercnt.options[num].value;
	show_centercnt_change(value);
}

function datasvr_centercnt_change(num,F)
{
	//var value = F.centercnt.options[num].value;
	//show_centercnt_change(value);

	partial_save(F, "datasvr_centercnt_change");
	
}
function show_collect_mession_change(num, F)
{
	collect_mession_partial_save(F, "collect_mession_change");
}

function ShowTrnsMode(num, trnspro)
{
	var F = document.centercfg.trnsmode;
	if(trnspro=="17") {
		if(num=="0") {
			show_layer_ext(F, 'id_serial', true);
			show_layer_ext(F, 'id_101_port', false);
		}else if(num=="1") {
			show_layer_ext(F, 'id_serial', false);
			show_layer_ext(F, 'id_101_port', false);
			
		}else if(num=="2") {
			show_layer_ext(F, 'id_serial', false);
			show_layer_ext(F, 'id_101_port', true);
		}
	}
}

function ShowTrnsMode_V25(num)
{
	var F = document.centercfg.trnsmode;
	
		if(num=="0") {
			show_layer_ext(F, 'id_serial', true);
			show_layer_ext(F, 'id_remote_client', false);
			show_layer_ext(F, 'id_101_port', false);
		}else if(num=="1") {
			show_layer_ext(F, 'id_serial', false);
			show_layer_ext(F, 'id_remote_client', true);
			show_layer_ext(F, 'id_101_port', false);
			
		}else if(num=="2") {
			show_layer_ext(F, 'id_serial', false);
			show_layer_ext(F, 'id_remote_client', false);
			show_layer_ext(F, 'id_101_port', true);
		}
	
}

function show_trnspro_change(num)
{
	var F = document.centercfg.trnspro;

	if(num == "1"||num=="12") {
		show_layer_ext(F, 'id_port', true);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_onenet_hy', false);
	 	show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
		
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);		
	}else if(num == "2") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', true);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	 	
	}
	else  if(num == "3") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', true);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	 	
	}
	else  if(num == "4"||num=="11"||num=="20"||num=="58") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', true);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		if(num=="20") {
			show_layer_ext(F, 'id_pointtab', true);
		}else {
			show_layer_ext(F, 'id_pointtab', false);
		}
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	 	
	}
	else  if(num == "5") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', true);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	 	
	}
	else  if(num == "6") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', true);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	 	
	}
	else  if(num == "7") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', true);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	 	
	}
	else  if(num == "8") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', true);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
	        show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	 	
	}
	else  if(num == "9") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', true);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);	
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false); 	
	}
	else  if(num == "10" || num=="21"||num=="23") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		if(num=="21") 
		{
			show_layer_ext(F, 'id_pubtopic', false);
			show_layer_ext(F, 'id_subpotic', false);
			show_layer_ext(F, 'id_clientid', false);
		}
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
	 	show_layer_ext(F, 'id_ctwing_ctrl', false);
		show_layer_ext(F, 'id_onenet', false);
	 	show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_public_cfg', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
	}
	else if(num == "13"){
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', true);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', true);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);	
		show_layer_ext(F, 'id_duobee', false); 
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	
	}
	else if(num=="14") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', true);
		show_layer_ext(F, 'id_bacnet_dev', true);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);	
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false); 	
	}
	else if(num == "15"){
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
	 	
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);	
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false); 	
	}
	else if(num == "16"||num=="17"){
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		if(num=="16") {
			show_layer_ext(F, 'id_mdbs', true);
		}else {
			show_layer_ext(F, 'id_mdbs', false);
		}
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', true);
		if(num=="17") {
			
			show_layer_ext(F, 'id_serial', true);
			show_layer_ext(F, 'id_iec101', true);
		}else {
			show_layer_ext(F, 'id_iec101', false);
			show_layer_ext(F, 'id_serial', false);
		}
		show_layer_ext(F, 'id_pointtab', true);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);	
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	 	
	}
	else if(num=="18"){
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_onenet_hy', true);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);
	}
	else if(num=="19"){
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', true);
		show_layer_ext(F, 'id_pointtab', true);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
		
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);	
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	
	}
	else if(num=="22") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', true);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);	
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);	
	}
	else if(num=="24"){
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', true);
		show_layer_ext(F, 'id_ctwing_ctrl', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);		
	}
	else if(num=="25"){
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);		
		
		show_layer_ext(F, 'id_ctwing_ctrl', true);
	}
	
	else  if(num == "15" || num=="26") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', true);
	 	show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
		if(num == "15")
		{
			show_layer_ext(F, 'id_close_time', false);
			show_layer_ext(F, 'id_public_mqtt_enc', false);
		}
		else
		{
			show_layer_ext(F, 'id_reporttype', false);
			show_layer_ext(F, 'id_qos', false);
			show_layer_ext(F, 'id_public_mqtt_enc', true);
		}
	}
	else  if(num == "27") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', true);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}
	else  if(num == "28") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', true);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}
	else  if(num == "29") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', true);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}
	else  if(num == "30") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', true);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}
	else  if(num == "31") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', true);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}
	else  if(num == "32") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', true);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}	
	else  if(num == "33") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', true);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', false);
	}	
	else  if(num == "34") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', true);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}	
	else  if(num == "35") {
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', true);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', true);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}	
	else  if(num == "36")
	{
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', true);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}
	else  if(num == "37")
	{
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', true);
		show_layer_ext(F, 'id_edu', false);
		show_layer_ext(F, 'id_public_cfg', true);
	}
	else  if(num == "38")
	{
		show_layer_ext(F, 'id_port', false);
		show_layer_ext(F, 'id_http', false);
		show_layer_ext(F, 'id_mqtt', false);
		show_layer_ext(F, 'id_mdbs', false);
		show_layer_ext(F, 'id_custom', false);
		show_layer_ext(F, 'id_mqtt_gizwits', false);
		show_layer_ext(F, 'id_baidu_ctrl', false);
		show_layer_ext(F, 'id_ali_ctrl', false);
		show_layer_ext(F, 'id_azure_ctrl', false);
		show_layer_ext(F, 'id_ff_mqtt', false);
		show_layer_ext(F, 'id_bacnet_bip', false);
		show_layer_ext(F, 'id_bacnet_mstp', false);
		show_layer_ext(F, 'id_bacnet_dev', false);
		show_layer_ext(F, 'id_iec104', false);
		show_layer_ext(F, 'id_iec101', false);
		show_layer_ext(F, 'id_pointtab', false);
		show_layer_ext(F, 'id_onenet_hy', false);
		show_layer_ext(F, 'id_serial', false);
		show_layer_ext(F, 'id_opc_svr', false);
		show_layer_ext(F, 'id_hj212', false);
		show_layer_ext(F, 'id_onenet', false);
		show_layer_ext(F, 'id_ucloud', false);
		show_layer_ext(F, 'id_duobee', false);
		show_layer_ext(F, 'id_xasn', false);
		show_layer_ext(F, 'id_unicloud', false);
		show_layer_ext(F, 'id_unilink', false);
		show_layer_ext(F, 'id_wtbl', false);
		show_layer_ext(F, 'id_telit', false);
		show_layer_ext(F, 'id_cosmo', false);
		show_layer_ext(F, 'id_sanyplatform', false);
		show_layer_ext(F, 'id_kaneda', false);
		show_layer_ext(F, 'id_sanyun', false);
		show_layer_ext(F, 'id_edu', true);
		show_layer_ext(F, 'id_public_cfg', true);
		show_layer_ext(F, 'id_public_mqtt_keepalive', false);
		show_layer_ext(F, 'id_public_datachange', false);
		show_layer_ext(F, 'id_public_datastore', false);
		show_layer_ext(F, 'id_public_data_store', false);
		show_layer_ext(F, 'id_public_clear', false);
	}
}


function multct_show_trnspro_change(num, idx)
{
	var F;
	var id_custom = "id_custom"+idx;
	var id_port = "id_port"+idx;
	
	if(idx=="2") {
		F = document.centercfg.trnspro2;
	}
	else if(idx=="3") {
		F = document.centercfg.trnspro3;
	}else if(idx=="4") {
		F = document.centercfg.trnspro4;
	}else if(idx=="5") {
		F = document.centercfg.trnspro5;
	}

	if(num=="5") {
		show_layer_ext(F, id_custom, true);
		show_layer_ext(F, id_port, false);
	}else {
		show_layer_ext(F, id_custom, false);
		show_layer_ext(F, id_port, true);
	}

}

function mult_trnspro_change(num,F,idx)
{
	var value;

	if(idx=="2") {
		value = F.trnspro2.options[num].value;
	}else if(idx=="3") {
		value = F.trnspro3.options[num].value;
	}else if(idx=="4") {
		value = F.trnspro4.options[num].value;
	}else if(idx=="5") {
		value = F.trnspro5.options[num].value;
	}
	multct_show_trnspro_change(value, idx);
}



function trnspro_change(num,F)
{
	var value = F.trnspro.options[num].value;
	show_trnspro_change(value);
}

function svr_trnspro_change(num,F)
{
	partial_save(F, "trnspro");
}

function SelTrnsMode(num,F)
{
	var value = F.trnsmode.options[num].value;
	var trnspro = F.trnspro.value;
	
	ShowTrnsMode(value, trnspro);
}

function SelTrnsMode_V25(num,F)
{
	var value = F.trnsmode.options[num].value;
	var trnspro = F.trnspro.value;
	
	ShowTrnsMode_V25(value, trnspro);
}


function Well_type_change(num,F)
{
    var value = F.well_type.options[num].value;
    if(value == "1") {
        //show_layer_ext(F, 'id_oil_well', true);
        //show_layer_ext(F, 'id_101_port', false);
    } else if(value == "2") {
        //show_layer_ext(F, 'id_oil_well', false);
        //show_layer_ext(F, 'id_101_port', false);

    }
}


function trns_proto_cfg_change(num,F)
{
	partial_save(F, "trnsprosel");
}

function trns_proto_subcfg_change(num,F)
{
	partial_save(F, "trnsprosubsel");
}

function onenet_qos_change(num,F)
{
	var value = F.onenet_qos.options[num].value;
}

function show_telit_dm_enable(num)
{
	if(num=="1") 
	{
	    show_layer_ext(document.centercfg.telit_dm_enable, 'id_ctrl_dm', true);
	}
	else
	{
	    show_layer_ext(document.centercfg.telit_dm_enable, 'id_ctrl_dm', false);
	}
}
function show_connect_type(num)
{
	if(num=="1") 
	{
	    show_layer_ext(document.centercfg.connect_type, 'id_subdev_check_cycle', true);
	}
	else
	{
	    show_layer_ext(document.centercfg.connect_type, 'id_subdev_check_cycle', false);
	}
	if(num=="2") 
	{
	    show_layer_ext(document.centercfg.connect_type, 'id_aliyun_param', false);
	}
	else
	{
	    show_layer_ext(document.centercfg.connect_type, 'id_aliyun_param', true);
	}
}
function show_ali_connect_type(num)
{
        if(num=="0")
        {
                show_layer_ext(document.centercfg.ali_connect_type, 'id_type1_5', true);
                show_layer_ext(document.centercfg.ali_connect_type, 'id_type1_1', true);
                show_layer_ext(document.centercfg.ali_connect_type, 'id_type1_2', false);
                show_layer_ext(document.centercfg.ali_connect_type, 'id_type1_3', false);
        }
        else
        {
                show_layer_ext(document.centercfg.ali_connect_type, 'id_type1_5', false);
                show_layer_ext(document.centercfg.ali_connect_type, 'id_type1_1', false);
                show_layer_ext(document.centercfg.ali_connect_type, 'id_type1_2', true);
                show_layer_ext(document.centercfg.ali_connect_type, 'id_type1_3', true);

        }
}
function show_ali_region_select(num)
{
	console.log("mqtt_region=%s", num);
        if(num=="3")
        {
        	console.log("show id_type1_4");
                show_layer_ext(document.centercfg.mqtt_region, 'id_type1_4', true);
        }
        else
        {
                show_layer_ext(document.centercfg.mqtt_region, 'id_type1_4', false);
        }
}

function show_unilink_connect_type(num)
{
	if(num=="1") 
	{
	    show_layer_ext(document.centercfg.unilink_connect_type, 'id_unilink_device_prefix', true);
	    show_layer_ext(document.centercfg.unilink_connect_type, 'id_unilink_subdev_pk', true);
	    show_layer_ext(document.centercfg.unilink_connect_type, 'id_unilink_subdev_devSecret', true);
	    show_layer_ext(document.centercfg.unilink_connect_type, 'id_unilink_subdev_check_cycle', true);
	}
	else
	{
	    show_layer_ext(document.centercfg.unilink_connect_type, 'id_unilink_device_prefix', false);
	    show_layer_ext(document.centercfg.unilink_connect_type, 'id_unilink_subdev_pk', false);
	    show_layer_ext(document.centercfg.unilink_connect_type, 'id_unilink_subdev_devSecret', false);
	    show_layer_ext(document.centercfg.unilink_connect_type, 'id_unilink_subdev_check_cycle', false);
	}
}
function aliyun_connect_type_change(num,F)
{
	var value = F.connect_type.options[num].value;
	show_connect_type(value);
}
function aliyun_connect_type_chose(num,F)
{
        var value = F.ali_connect_type.options[num].value;
        show_ali_connect_type(value);
}
function aliyun_region_select(num,F)
{
        var value = F.mqtt_region.options[num].value;
        show_ali_region_select(value);
}

function unilink_connect_type_change(num,F)
{
	var value = F.unilink_connect_type.options[num].value;
	show_unilink_connect_type(value);
}
function show_wkmode_change(num)
{
	if(num=="1") 
	{
		show_layer_ext(document.centercfg.wkmode, 'id_listen_port', false);
		show_layer_ext(document.centercfg.wkmode, 'id_svr_addr', true);
	} 
	else if(num=="2") 
	{
		show_layer_ext(document.centercfg.wkmode, 'id_listen_port', true);
		show_layer_ext(document.centercfg.wkmode, 'id_svr_addr', false);
	}
}
function show_wkmode_change_slave(num, idx)
{
	
	if(num=="1") 
	{
		show_layer_ext(document.centercfg.wkmode, 'id_lan_remoteip', true);
	}
	else if(num=="2") 
	{
		show_layer_ext(document.centercfg.wkmode, 'id_lan_remoteip', false);
	}
}
function show_wkmode_change_v25(num)
{
	if(num=="1") {
		show_layer_ext(document.centercfg.wkmode, 'id_listen_port', false);
		show_layer_ext(document.centercfg.wkmode, 'id_remote_client', true);
	} else if(num=="2") {
		show_layer_ext(document.centercfg.wkmode, 'id_listen_port', true);
		show_layer_ext(document.centercfg.wkmode, 'id_remote_client', false);
	}
}

function wkmode_change(num,F)
{
	var value = F.wkmode.options[num].value;
	show_wkmode_change(value);
}
function wkmode_change_slave(num,F,idx)
{
	var value;
	if(idx=="6") 
	{
		value = F.wkmode6.options[num].value;
	}
	else if(idx=="7") 
	{
		value = F.wkmode7.options[num].value;
	}
	else if(idx=="8") 
	{
		value = F.wkmode8.options[num].value;
	}
	else if(idx=="9") 
	{
		value = F.wkmode9.options[num].value;
	}
	show_wkmode_change_slave(value, idx);
}

function wkmode_change_v25(num,F)
{
	var value = F.wkmode.options[num].value;
	show_wkmode_change_v25(value);
}
function tcp_conntype_change_v25(num,F)
{
	var value = F.tcp_conntype.options[num].value;
	show_tcp_conntype_change(value);
}
function show_tcp_conntype_change(num)
{
	if(num=="1") 
	{
		show_layer_ext(document.centercfg.tcp_conntype, 'id_mettler_listen_port', false);
		show_layer_ext(document.centercfg.tcp_conntype, 'id_mettler_svr_addr', true);
	} 
	else if(num=="2") 
	{
		show_layer_ext(document.centercfg.tcp_conntype, 'id_mettler_listen_port', true);
		show_layer_ext(document.centercfg.tcp_conntype, 'id_mettler_svr_addr', false);
	}
}

function show_sslmode_change(num, mode)
{
	var F;
	if(mode=="1") 
	{
		if(num=="10")
		{
			F = document.centercfg.sslmode;
			show_layer_ext(F, 'id_psk', false);
			show_layer_ext(F, 'id_ca', false);
		}		
		else if(num=="26")
		{
			F = document.centercfg.public_sslmode;
			show_layer_ext(F, 'id_public_psk', false);
			show_layer_ext(F, 'id_public_ca', false);
		}
	} 
	else 
	{
		if(num=="10")
		{
			F = document.centercfg.sslmode;
			show_layer_ext(F, 'id_psk', true);
			show_layer_ext(F, 'id_ca', true);
		}
		else if(num=="26")
		{
			F = document.centercfg.public_sslmode;
			show_layer_ext(F, 'id_public_psk', true);
			show_layer_ext(F, 'id_public_ca', true);
		}
	}
}

function show_sslmode_change_v25(num)
{
	var F = document.centercfg.sslmode;

	if(num=="1")
	{
		show_layer_ext(F, 'id_psk', true);
		show_layer_ext(F, 'id_ca', false);
	}		
	else 
	{
		show_layer_ext(F, 'id_psk', false);
		show_layer_ext(F, 'id_ca', true);
	}

}

function sslmode_change(num, F)
{
	var value = F.sslmode.options[num].value;
	show_sslmode_change_v25(value);
}

function show_sn_change(num)
{
	if(num=="1") {
		show_layer_ext(document.centercfg.usesn, 'id_clientid', true);
	} else {
		show_layer_ext(document.centercfg.usesn, 'id_clientid', false);
	}
}

function sn_change(num,F)
{
	var value = F.usesn.options[num].value;
	show_sn_change(value);
}
function show_aplpro_change(num)
{
	if(document.centercfg.devtyp.value==PLC_IEC_101_MASTER) 
	{
		show_layer_ext(document.centercfg.devtyp, 'id_proto', true);
		show_layer_ext(document.centercfg.devtyp, 'id_trns', false);
		show_layer_ext(document.centercfg.devtyp, 'id_mettler', false);
		return;
	}
	if(num=="0") 
	{
		show_layer_ext(document.centercfg.devtyp, 'id_proto', true);
		show_layer_ext(document.centercfg.devtyp, 'id_trns', false);
		show_layer_ext(document.centercfg.devtyp, 'id_mettler', false);
	}
	else if(num=="2") 
	{
		show_layer_ext(document.centercfg.devtyp, 'id_proto', false);
		show_layer_ext(document.centercfg.devtyp, 'id_trns', false);
		show_layer_ext(document.centercfg.devtyp, 'id_mettler', true);
	}
	else 
	{
		show_layer_ext(document.centercfg.devtyp, 'id_proto', false);
		show_layer_ext(document.centercfg.devtyp, 'id_trns', true);
		show_layer_ext(document.centercfg.devtyp, 'id_mettler', false);
	}
}
function show_mdbs_devID_change(num)
{
	var F = document.centercfg.mdbsnum;
	if(num=="1")
	{
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_1', true);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_2', false);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_3', false);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_4', false);
	}
	else if(num=="2")
	{
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_1', true);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_2', true);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_3', false);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_4', false);
	}
	else if(num=="3")
	{
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_1', true);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_2', true);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_3', true);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_4', false);
	}
	else if(num=="4")
	{
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_1', true);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_2', true);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_3', true);
		show_layer_ext(document.centercfg.mdbsnum, 'id_Slave_4', true);
	}

}
function mdbs_devID_change(num,F)
{
	var value = F.mdbsnum.options[num].value;
	show_mdbs_devID_change(value);
}

function aplpro_change(num,F)
{
	partial_save(F, "aplpro");
/*
	var value = F.aplpro.options[num].value;
	show_aplpro_change(value);*/
}

function show_ioaplpro_change(num)
{
	if(chn_g == "6") {
		if(num=="1") {
			show_layer_ext(document.centercfg.ioaplpro, 'id_trns_ioctl', true);
			show_layer_ext(document.centercfg.ioaplpro, 'id_mqtt_ioctl', false);
		}else {
			show_layer_ext(document.centercfg.ioaplpro, 'id_trns_ioctl', false);
			show_layer_ext(document.centercfg.ioaplpro, 'id_mqtt_ioctl', true);
		}
	}
}

function ioaplpro_change(num,F)
{
	var value = F.ioaplpro.options[num].value;
	show_ioaplpro_change(value);
}



function show_manufacturer(num,curval)
{	
	var argname = "devtype";
	var selvl = document.getElementById(argname);
	selvl.options.length = 0;
	var usecom = 0;
    	if(chn_g=="1"||chn_g=="2"||chn_g=="3"||chn_g=="4"||chn_g=="5")
    	{
		usecom =1;
    	}else {
    		usecom =0;
    	}
	 if(num=="1") {
	 	//SIEMENS
		var myopt=document.createElement("OPTION");

		if(usecom) {
			myopt.value="1";
			myopt.text="S7-200-PPI";
			if(curval == "1")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="3";
			myopt.text="S7-300-MPI";
			if(curval == "3")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="17";
			myopt.text="S7-200-SMART";
			if(curval == "17")
				myopt.selected="selected";
			selvl.add(myopt);

		}else {
			myopt=document.createElement("OPTION");
			myopt.value="7";
			myopt.text="S7-300-TCP";
			if(curval == "7")
				myopt.selected="selected";
			selvl.add(myopt);	


			myopt=document.createElement("OPTION");
			myopt.value="10";
			myopt.text="S7-200-SMART";
			if(curval == "10")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="11";
			myopt.text="S7-1200-TCP";
			if(curval == "11")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_PROFINET;
			myopt.text="PROFINET";
			if(curval == PLC_TYPE_PROFINET)
				myopt.selected="selected";
			selvl.add(myopt);
		
		}
		
		
	}else if(num=="2") {
		//MITSUBISHI
		if(usecom) {
			var myopt=document.createElement("OPTION");
			myopt.value="4";
			myopt.text="FX0-FX1-FX2";
			if(curval == "4")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="29";
			myopt.text="FX3U-FX3G";
			if(curval == "29")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="39";
			myopt.text="Mitsubishi-Q02";
			if(curval == "39")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_MITSUBISHI_Q02U;
			myopt.text="Mitsubishi-Q02U";
			if(curval == PLC_TYPE_MITSUBISHI_Q02U)
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_MITSUBISHI_MELSEC4C_QL;
			myopt.text="MELSEC4C_QL";
			if(curval == PLC_TYPE_MITSUBISHI_MELSEC4C_QL)
				myopt.selected="selected";
			selvl.add(myopt);
			
		}else {
			var myopt=document.createElement("OPTION");
			myopt.value="30";
			myopt.text="FX5U";
			if(curval == "30")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_FX3U_ETH;
			myopt.text="Mitsubishi FX3U-ENET-L_Eth";
			if(curval == PLC_TYPE_FX3U_ETH)
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_MITSUBSHI_MELSEC_ETHBIN;
			myopt.text="Mitsubshi_Melsec_EthBin";
			if(curval == PLC_TYPE_MITSUBSHI_MELSEC_ETHBIN)
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_MITSUBSHI_MELSEC_ETHASCII;
			myopt.text="Mitsubshi_Melsec_EthAscii";
			if(curval == PLC_TYPE_MITSUBSHI_MELSEC_ETHASCII)
				myopt.selected="selected";
			selvl.add(myopt);

			
		}
	}
	else if(num=="5") {
		//Schneider
		if(usecom) {
			myopt=document.createElement("OPTION");
			myopt.value="15";
			myopt.text="Schneider_mdbs_rtu";
			if(curval == "15")
				myopt.selected="selected";
			selvl.add(myopt);
		}else {
			myopt=document.createElement("OPTION");
			myopt.value="16";
			myopt.text="Schneider_mdbs_tcp";
			if(curval == "16")
				myopt.selected="selected";
			selvl.add(myopt);
		}
	}else if(num=="3") {
		//LS
		var myopt=document.createElement("OPTION");
		if(usecom) {
			myopt=document.createElement("OPTION");
			myopt.value="13";
			myopt.text="LS_XGB_CNET";
			if(curval == "13")
				myopt.selected="selected";
			selvl.add(myopt);
		}else {
			myopt=document.createElement("OPTION");
			myopt.value="14";
			myopt.text="LS_XGB_CNET";
			if(curval == "14")
				myopt.selected="selected";
			selvl.add(myopt);
		}
	}else if(num=="7"){
	
		//hollysys_mdbs_rtu
		if(usecom) {
			myopt=document.createElement("OPTION");
			myopt.value="18";
			myopt.text="LE/LK220";
			if(curval == "18")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="19";
			myopt.text="LK210";
			if(curval == "19")
				myopt.selected="selected";
			selvl.add(myopt);
		}else {
			myopt=document.createElement("OPTION");
			myopt.value="20";
			myopt.text="LE/LK220";
			if(curval == "20")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="21";
			myopt.text="LK210";
			if(curval == "21")
				myopt.selected="selected";
			selvl.add(myopt);
		}
	}
	else if(num=="9") {
		//THINGET
		var myopt=document.createElement("OPTION");
		if(usecom) {
			myopt=document.createElement("OPTION");
			myopt.value="22";
			myopt.text="XD-XL";
			if(curval == "22")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="24";
			myopt.text="XC";
			if(curval == "24")
				myopt.selected="selected";
			selvl.add(myopt);
		}else {
			myopt=document.createElement("OPTION");
			myopt.value="23";
			myopt.text="XD-XL";
			if(curval == "23")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="25";
			myopt.text="XC";
			if(curval == "25")
				myopt.selected="selected";
			selvl.add(myopt);
		}
	}
	else if(num=="8"){
		//Haiwell
		var myopt=document.createElement("OPTION");
		if(usecom) {
			myopt=document.createElement("OPTION");
			myopt.value="26";
			myopt.text="ModbusRtu";
			if(curval == "26")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="27";
			myopt.text="ModbusAscii";
			if(curval == "27")
				myopt.selected="selected";
			selvl.add(myopt);
		}
	}else if(num=="10"){
		//delta
		var myopt=document.createElement("OPTION");
		if(usecom) {
			myopt=document.createElement("OPTION");
			myopt.value="31";
			myopt.text="DELTA DVP";
			if(curval == "31")
				myopt.selected="selected";
			selvl.add(myopt);

		}else {
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_DELTA_DVP_MDBSTCP;
			myopt.text="DELTA DVP ModusTCP";
			if(curval == PLC_TYPE_DELTA_DVP_MDBSTCP)
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_DELTA_AS228T_TCP;
			myopt.text="DELTA AS228T-TCP";
			if(curval == PLC_DELTA_AS228T_TCP)
				myopt.selected="selected";
			selvl.add(myopt);

		}
	}else if(num=="6") {
		//dianli
		var myopt=document.createElement("OPTION");
		if(usecom) {
			myopt.value=PLC_IEC_101_MASTER;
			myopt.text="101";
			if(curval == PLC_IEC_101_MASTER)
				myopt.selected="selected";
			selvl.add(myopt);
			
			myopt=document.createElement("OPTION");
			myopt.value="8";
			myopt.text="DLT645-2007";
			if(curval == "8")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="9";
			myopt.text="DLT645-1997";
			if(curval == "9")
				myopt.selected="selected";
			selvl.add(myopt);
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_DNP3;
			myopt.text="DNP3.0";
			if(curval == PLC_TYPE_DNP3)
				myopt.selected="selected";
			selvl.add(myopt);

		}
		else {
			myopt=document.createElement("OPTION");
			myopt.value="6";
			myopt.text="104";
			if(curval == "6")
				myopt.selected="selected";
			selvl.add(myopt);
			myopt=document.createElement("OPTION");
			myopt.value="5";
			myopt.text="101";
			if(curval == "5")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_DNP3;
			myopt.text="DNP3.0";
			if(curval == PLC_TYPE_DNP3)
				myopt.selected="selected";
			selvl.add(myopt);
		}
	}
	else if(num=="4") {
		if(usecom) {
			var myopt=document.createElement("OPTION");
			myopt.value="0";
			myopt.text="Modbus Rtu";
			if(curval == "0")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_MODBUS_ASCII;
			myopt.text="Modbus ASCII";
			if(curval == PLC_TYPE_MODBUS_ASCII)
				myopt.selected="selected";
			selvl.add(myopt);
		}else {
			
			var myopt=document.createElement("OPTION");
			myopt.value="12";
			myopt.text="Modbus TCP";
			if(curval == "12")
				myopt.selected="selected";
			selvl.add(myopt);
			if(keliuji=="1") {
				myopt=document.createElement("OPTION");
				myopt.value="32";
				//myopt.text="%E5%AE%A2%E6%B5%81%E8%AE%A1";
				myopt.text=smtgw.keliuji;
				if(curval == "32")
					myopt.selected="selected";
				selvl.add(myopt);
			}
		
			
		}
	}
	else if(num=="11"){
		//opc_ua
		if(!usecom) {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value="40";
			myopt.text="OPC_UA";
			if(curval == "40")
					myopt.selected="selected";
				selvl.add(myopt);
		}

		
	}
	else if(num=="12") {
		var myopt=document.createElement("OPTION");

		if(usecom) {
			myopt.value="33";
			myopt.text="H1uH2u RTU";
			if(curval == "33")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="35";
			myopt.text="H3u RTU";
			if(curval == "35")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="37";
			myopt.text="H5u RTU";
			if(curval == "37")
				myopt.selected="selected";
			selvl.add(myopt);

		}else {
			myopt=document.createElement("OPTION");
			myopt.value="34";
			myopt.text="H1uH2u TCP";
			if(curval == "34")
				myopt.selected="selected";
			selvl.add(myopt);	


			myopt=document.createElement("OPTION");
			myopt.value="36";
			myopt.text="H3u TCP";
			if(curval == "36")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="38";
			myopt.text="H5u TCP";
			if(curval == "38")
				myopt.selected="selected";
			selvl.add(myopt);
		
		}
	}
	else if(num=="13")
	{
		//M_BUS
		if(usecom) 
		{
			var myopt=document.createElement("OPTION");		
			//myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_CJT188;
			myopt.text="CJT188";
			if(curval == PLC_TYPE_CJT188)
					myopt.selected="selected";
				selvl.add(myopt);
		}		
	}else if(num=="14")
	{
		//OMRON
		if(usecom) 
		{
			var myopt=document.createElement("OPTION");		
			//myopt=document.createElement("OPTION");
			myopt.value="42";
			myopt.text="OMRON_CJ-CS";
			if(curval == "42")
					myopt.selected="selected";
				selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="43";
			myopt.text="OMRON_CV";
			if(curval == "43")
					myopt.selected="selected";
				selvl.add(myopt);
		}else {
			//PLC_TYPE_PLC_TYPE_OMRON_CJ_CS_TCP
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_OMRON_CJ_CS_TCP;
			myopt.text="OMRON_CJ-CS-CP EtherNetTCP";
			if(curval == PLC_TYPE_OMRON_CJ_CS_TCP)
					myopt.selected="selected";
				selvl.add(myopt);
		}
	}
	else if(num=="15"){
		//panasonic
		if(usecom) {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_PANASONIC_FPX;
			myopt.text="PANASONIC_FPX";
			if(curval == PLC_TYPE_PANASONIC_FPX)
					myopt.selected="selected";
				selvl.add(myopt);
		}
		else {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_PANASONIC_FPX_ETH;
			myopt.text="PANASONIC_FPX_ETH";
			if(curval == PLC_TYPE_PANASONIC_FPX_ETH)
					myopt.selected="selected";
				selvl.add(myopt);
		}

		
	}
	else if(num=="16"){
		//FAETK
		if(usecom) {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_FATEK;
			myopt.text="FATEK";
			if(curval == PLC_TYPE_FATEK)
					myopt.selected="selected";
				selvl.add(myopt);
		}else {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_FATEK;
			myopt.text="FATEK";
			if(curval == PLC_TYPE_FATEK)
					myopt.selected="selected";
				selvl.add(myopt);
		}

		
	}
	else if(num=="17") {
		//PLC_TYPE_KEWEI_LP_MDBSRTU
		if(usecom) {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_KEWEI_LP_MDBSRTU;
			myopt.text="KEWEI LP-ModbusRTU";
			if(curval == PLC_TYPE_KEWEI_LP_MDBSRTU)
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_KEWEI_LP;
			myopt.text="KEWEI LP";
			if(curval == PLC_TYPE_KEWEI_LP)
				myopt.selected="selected";
			selvl.add(myopt);
		}else {
			;
		}

	}
	else if(num=="18") {
		//PLC_TYPE_BACNET
		if(usecom) {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_BACNET;
			myopt.text="BACNET_MSTP";
			if(curval == PLC_TYPE_BACNET)
				myopt.selected="selected";
			selvl.add(myopt);
		}else {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_BACNET;
			myopt.text="BACNET_BIP";
			if(curval == PLC_TYPE_BACNET)
				myopt.selected="selected";
			selvl.add(myopt);
		}

	}
	else if(num=="20") {
		//PLC_TYPE_ROCKWELL_MIRCOLOGIX
		if(usecom) {
			;
		}else {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_ROCKWELL_MIRCOLOGIX;
			myopt.text="ROCKWELL_MIRCOLOGIX";
			if(curval == PLC_TYPE_ROCKWELL_MIRCOLOGIX)
				myopt.selected="selected";
			selvl.add(myopt);
		}

	}
	else if(num=="22") {
		//PLC_TYPE_SNMP
		if(usecom) {
			;
		}else {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_SNMP;
			myopt.text="SNMP";
			if(curval == PLC_TYPE_SNMP)
				myopt.selected="selected";
			selvl.add(myopt);
		}

	}
	else if(num=="21") {
		if(usecom) {
			;
		}else {
			var myopt=document.createElement("OPTION");
			
			myopt=document.createElement("OPTION");
			myopt.value=PLC_TYPE_PQMTC;
			myopt.text="电能质量监测终端通讯";
			if(curval == PLC_TYPE_PQMTC)
				myopt.selected="selected";
			selvl.add(myopt);
		}

	}
	else {
		
		/*var myopt=document.createElement("OPTION");
		if(usecom) {
			myopt.value="5";
			myopt.text="101";
			if(curval == "5")
				myopt.selected="selected";
			selvl.add(myopt);
			
			myopt=document.createElement("OPTION");
			myopt.value="8";
			myopt.text="DLT645-2007";
			if(curval == "8")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="9";
			myopt.text="DLT645-1997";
			if(curval == "9")
				myopt.selected="selected";
			selvl.add(myopt);
			

			myopt=document.createElement("OPTION");
			myopt.value="0";
			myopt.text="Modbus Rtu";
			if(curval == "0")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="28";
			myopt.text="DNP3.0";
			if(curval == "28")
				myopt.selected="selected";
			selvl.add(myopt);
		}else {
			myopt=document.createElement("OPTION");
			myopt.value="12";
			myopt.text="Modbus TCP";
			if(curval == "12")
				myopt.selected="selected";
			selvl.add(myopt);	

			myopt=document.createElement("OPTION");
			myopt.value="6";
			myopt.text="104";
			if(curval == "6")
				myopt.selected="selected";
			selvl.add(myopt);

			myopt=document.createElement("OPTION");
			myopt.value="28";
			myopt.text="DNP3.0";
			if(curval == "28")
				myopt.selected="selected";
			selvl.add(myopt);
		}
*/
	}

}

function manufacturer_change(num,F)
{
	partial_save(F, "manufacturer");
	/*
	var value = F.manufacturer.options[num].value;
	show_manufacturer(value, cur_devtyp_val);*/
}

function set_com_param(num)
{
	if(num=="1"||num=="17") {
		//smat200&200ppi
		document.centercfg.com_baudrate.value="9600";
		document.centercfg.com_parity.value="2";
	}
	else if(num=="3") {
		//s7300-mpi
		document.centercfg.com_baudrate.value="38400";
		document.centercfg.com_parity.value="1";
	}
	else if(num=="15") {
		//tm200
		document.centercfg.com_baudrate.value="19200";
		document.centercfg.com_parity.value="2";
	}
	else if(num=="4"||num=="29"||num=="31") {
		//fx1s,fx3u3g,delta
		document.centercfg.com_baudrate.value="9600";
		document.centercfg.com_parity.value="2";
		document.centercfg.com_databit.value="7";
	}else if(num=="22"||num=="24") {
		//XD-XL
		document.centercfg.com_baudrate.value="19200";
		document.centercfg.com_parity.value="2";
		document.centercfg.com_databit.value="8";
	}
	else if(num=="26"||num=="27") {
		//HaiWell
		document.centercfg.com_baudrate.value="19200";
		document.centercfg.com_stopbit.value="2";
		document.centercfg.com_databit.value="8";
	}
	else if(num=="8"||num=="9") {
		//dlt645
		document.centercfg.com_baudrate.value="1200";
		document.centercfg.com_parity.value="2";
		document.centercfg.com_databit.value="8";
	}else {
		document.centercfg.com_baudrate.value="115200";
		document.centercfg.com_parity.value="0";
		document.centercfg.com_databit.value="8";
	}
}

function show_devtyp(num)
{
	
	if(aplpro=="1") {
		return;
	}

	show_layer_ext(document.centercfg.devtyp, 'id_plc_tcp', true);
	show_layer_ext(document.centercfg.chn, 'id_lan', false);
	if(num!=PLC_TYPE_PQMTC)
	{
		show_layer_ext(document.centercfg.devtyp, 'id_pqmtc', false);
	}
	if((num!="5")&&(num!="6")) {
		show_layer_ext(document.centercfg.devtyp, 'id_acq_intv', true);
		show_layer_ext(document.centercfg.devtyp, 'id_acq_timeout', true);
		show_layer_ext(document.centercfg.devtyp, 'id_acq_cycle', true);
	}
	if(num=="0"||num=="12"||num=="32"||num==PLC_TYPE_MODBUS_ASCII) {
		show_layer_ext(document.centercfg.devtyp, 'id_mdbs_pa', true);
		 if(num=="32") {
			show_layer_ext(document.centercfg.chn, 'id_lan', true);
		}
		
		show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', false);
		show_layer_ext(document.centercfg.devtyp, 'id_local_addr', false);
		show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
		show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);	
		show_layer_ext(document.centercfg.devtyp, 'acqsvr_dnp3_id', false);
		show_layer_ext(document.centercfg.devtyp, 'id_iec', false);
	}

	else {
		show_layer_ext(document.centercfg.devtyp, 'id_mdbs_pa', false);
		show_layer_ext(document.centercfg.devtyp, 'id_local_addr', true);
		show_layer_ext(document.centercfg.devtyp, 'acqsvr_dnp3_id', false);
		show_layer_ext(document.centercfg.devtyp, 'id_iec', false);
		if(num=="1") {
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', true);
		}
		else if(num=="3"||num=="7"||num=="10"||num=="11"||num=="17") {
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', true);
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);
		}else if(num=="4"||num=="29"||num=="30"
		||num=="39"||num==PLC_TYPE_MITSUBSHI_MELSEC_ETHBIN||num==PLC_TYPE_MITSUBSHI_MELSEC_ETHASCII
		||num==PLC_TYPE_FX3U_ETH||num==PLC_TYPE_MITSUBISHI_MELSEC4C_QL||num==PLC_TYPE_MITSUBISHI_Q02U) {
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', true);
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);
		}
		else if(num=="5"||num=="6") {
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', true);
			show_layer_ext(document.centercfg.devtyp, 'id_acq_intv', false);
			show_layer_ext(document.centercfg.devtyp, 'id_acq_timeout', false);
			show_layer_ext(document.centercfg.devtyp, 'id_acq_cycle', false);
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'id_iec', true);

			if(num=="6") {
				show_layer_ext(document.centercfg.devtyp, 'id_acqsvr_T', true);				
				show_layer_ext(document.centercfg.devtyp, 'id_104dev', true);
				
			}else {
				show_layer_ext(document.centercfg.devtyp, 'id_acqsvr_T', false);
				show_layer_ext(document.centercfg.devtyp, 'id_104dev', false);
			}
			
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);
		}
		else if(num=="8"||num=="9") {
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', false);		
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', true);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);
		}
		else if(num=="13"||num=="14") {
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', true);
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);
		}
		else if(num=="15"||num=="16"||num=="18"||num=="19"||num=="20"||num=="21"||
			num=="22"||num=="23"||num=="24"||num=="25"||num=="26"||num=="27"||num=="31"
			||num=="38"||num=="40"||num=="42"||num=="43"||num==PLC_TYPE_PANASONIC_FPX
			||num==PLC_TYPE_OMRON_CJ_CS_TCP||num==PLC_TYPE_FATEK||num==PLC_TYPE_DELTA_DVP_MDBSTCP
			||num==PLC_TYPE_INVANCE_H1UH2U_RTU||num==PLC_TYPE_INVANCE_H1UH2U_TCP
			||num==PLC_TYPE_INVANCE_H3U_RTU||num==PLC_TYPE_INVANCE_H3U_TCP
			||num==PLC_TYPE_INVANCE_H5U_RTU||num==PLC_TYPE_INVANCE_H5U_TCP
			||num==PLC_DELTA_AS228T_TCP||num==PLC_TYPE_PANASONIC_FPX_ETH
			||num==PLC_TYPE_KEWEI_LP_MDBSRTU||num==PLC_TYPE_KEWEI_LP
			) {
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', true);
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);
		}else if(num=="28") {
			//DNP3
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', true);
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);
			show_layer_ext(document.centercfg.devtyp, 'acqsvr_dnp3_id', true);
		}else if(num==PLC_TYPE_CJT188) {
			//Mbus
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', false);
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', true);
		}
		else if(num==PLC_TYPE_PQMTC) {
			show_layer_ext(document.centercfg.devtyp, 'id_pqmtc', true);
			show_layer_ext(document.centercfg.devtyp, 'id_plc_cmd', false);
			show_layer_ext(document.centercfg.devtyp, 'id_local_addr', false);
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);	
			show_layer_ext(document.centercfg.devtyp, 'acqsvr_dnp3_id', false);
			show_layer_ext(document.centercfg.devtyp, 'id_iec', false);
		}
		else{
			show_layer_ext(document.centercfg.devtyp, 'id_iec', false);
			show_layer_ext(document.centercfg.devtyp, 'id_dlt645_07', false);
			show_layer_ext(document.centercfg.devtyp, 'acqsvr_dnp3_id', false);
			show_layer_ext(document.centercfg.devtyp, 'id_m_bus', false);
		}
	}
}

function devtyp_change(num,F)
{
	partial_save(F, "devtyp");

	/*var value = F.devtyp.options[num].value;
	set_com_param(value);
	show_devtyp(value);*/
}

function plc_datatype_change(protype, selname,idx, curval)
{
	if(skip_other_plc(protype)) return;
	
	console.log("protype=%s", protype);
	var usecom = 0;
    	if(chn_g=="1"||chn_g=="2"||chn_g=="3"||chn_g=="4"||chn_g=="5")
    	{
		usecom =1;
    	}else {
    		usecom =0;
    	}

	var regtyp=get_reg_type(protype, idx);
	
	var i=0;
	console.log("regtyp:%s", regtyp);

    	if(regtyp=="None") {
		return;
    	}
    	var selvl = document.getElementById(regtyp);
    	var idxval= document.getElementById(selname).value;
	get_reg_str(protype, usecom);
	console.log("idxval:%s", idxval);
	selvl.options.length = 0;
	var datalen = get_data_length(idxval);
	console.log("len:%d", datalen);
	if(misc_plc_regtyp_change(protype, selvl, datalen,usecom,curval)) {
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


function rgsttype_change(protype, selname,rgstname)
{
	var devtype = ""+protype;
	var idxval= document.getElementById(rgstname).value;
	console.log("devtype:%s,selname:%s, idxval:%s", devtype, selname, idxval);
	
	var elm0 = document.getElementById(selname);
	if(devtype=="3"||devtype=="7") {
		if(idxval=="DBn_DBX(65534.7)"||idxval=="DBn.DBW(65534)"||idxval=="DBn.DBD(65534)"
			||idxval=="DBn_DBW(65534)"||idxval=="DBn_DBD(65534)") {
			choose_enable(elm0);
		}else {
			choose_disable(elm0);
		}
	}
	if(devtype=="10"||devtype=="17") {
		if(idxval=="VW"||idxval=="VD"||idxval=="VByte") {
			choose_enable(elm0);
		}else {
			choose_disable(elm0);
		}
	}
	if(devtype=="11") {
		if(idxval=="DBn_DBX(65535.7)"||idxval=="DBn.DBW(65534)"||idxval=="DBn.DBD(65532)") {
			choose_enable(elm0);
		}else {
			choose_disable(elm0);
		}
	}

	
}

function plc_check_dataid_2()
{
	
	var t = document.getElementById("id_mdbs_table");
	var val=new Array();
	var cnt=0;
	console.log("t.rows.length:%d", t.rows.length);
	
	if(t.rows.length<=2){
		return;
	}
	else {
		console.log("t.rows[2].cells.length:%d", t.rows[2].cells.length);
		if(t.rows[2].cells.length<10) return;
	}
        for(var i=0;i<t.rows.length;i++){  
		if(t.rows[i].cells[8]!=null) {
			var tmp = t.rows[i].cells[8].childNodes[0];
			if((tmp.value!="")&&(tmp.value!="undefined")) {
				val[cnt]=tmp.value;
				cnt++;
			}
		}
        }  
	
	var nary=val.sort();
	for(var ii=0;ii<val.length-1;ii++){
	   if (nary[ii]==nary[ii+1]){
	        alert(smtgw.dataid_exist+":"+nary[ii]);
		return 1;
	   }
	}

	return 0;
	
}

function add_group_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_group_cmds";
	F.submit();
}
function del_group_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_group_cmds";
	F.submit();
}
function save_group_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_group_cmds";
	F.submit();
}

function add_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function del_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_mut";
	F.chn.value = chn_g;
	F.submit();
}

function save_cmd_submit(F)
{
	//if(plc_check_dataid_2())
	//	return;
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_mdbs_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_mdbs_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}

function del_mdbs_tcp_dev_submit(F, I)
{	
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_mdbs_tcp_dev";
	F.del_value.value=I;
	F.chn.value = chn_g;
	F.submit();
}
function save_mdbs_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_mdbs_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}

function add_plc_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_plc_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}

function del_plc_tcp_dev_submit(F, I)
{	
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_plc_tcp_dev";
	F.del_value.value=I;
	F.chn.value = chn_g;
	F.submit();
}
function save_plc_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_plc_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}

function save_plc_pqmtc_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_plc_pqmtc";
	F.chn.value = chn_g;
	F.submit();
}

function add_s7_200_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_s7_200_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function del_s7_200_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_s7_200_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_s7_200_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_s7_200_mut";
	F.chn.value = chn_g;
	F.submit();
}

function save_s7_200_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_s7_200_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_s7_300_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_s7_300_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function del_s7_300_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_s7_300_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_s7_300_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_s7_300_mut";
	F.chn.value = chn_g;
	F.submit();
}


function save_s7_300_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_s7_300_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_s7_200_tcp_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_s7_200_tcp";
	F.chn.value = chn_g;
	F.submit();
}

function del_s7_200_tcp_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_s7_200_tcp";
	F.chn.value = chn_g;
	F.submit();
}

function add_s7_200_tcp_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_s7_200_tcp_mut";
	F.chn.value = chn_g;
	F.submit();
}

function save_s7_200_tcp_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_s7_200_tcp";
	F.chn.value = chn_g;
	F.submit();
}

function add_s7_200_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_s7_200_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}

function del_s7_200_tcp_dev_submit(F,I) {
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_s7_200_tcp_dev";
	F.del_value.value=I;
	F.chn.value = chn_g;
	F.submit();
}

function save_s7_200_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_s7_200_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}

function add_s7_300_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_s7_300_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}

function del_s7_300_tcp_dev_submit(F,I) {
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_s7_300_tcp_dev";
	F.del_value.value=I;
	F.chn.value = chn_g;
	F.submit();
}

function save_s7_300_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_s7_300_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}

function add_iec104_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_iec104_dev";
	F.chn.value = chn_g;
	F.submit();
}

function del_iec104_dev_submit(F,I) {
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_iec104_dev";
	F.del_value.value=I;
	F.chn.value = chn_g;
	F.submit();
}

function save_iec104_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_iec104_dev";
	F.chn.value = chn_g;
	F.submit();
}

function addr_ctrl_dnp3_add_submit(F) {
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_addr_dnp3_ctrl";
	F.chn.value = chn_g;
	F.submit();
}		
function addr_ctrl_dnp3_del_submit(F,I) {
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_addr_dnp3_ctrl";
	F.chn.value = chn_g;
	F.del_value.value=I;
	F.submit();
}
function addr_ctrl_dnp3_save_submit(F) {
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_addr_dnp3_ctrl";
	F.chn.value = chn_g;
	F.submit();
}

function add_fx1s_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_fx1s_cmd";
	F.chn.value = chn_g;
	F.submit();
}


function del_fx1s_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_fx1s_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_fx1s_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_fx1s_mut";
	F.chn.value = chn_g;
	F.submit();
}


function save_fx1s_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_fx1s_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_ls_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_ls_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function del_ls_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_ls_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_ls_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_ls_mut";
	F.chn.value = chn_g;
	F.submit();
}


function save_ls_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_ls_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_tm200_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_tm200_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function del_tm200_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_tm200_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_tm200_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_tm200_mut";
	F.chn.value = chn_g;
	F.submit();
}


function save_tm200_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_tm200_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_plc_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_plc_cmds";
	F.chn.value = chn_g;
	F.submit();
}

function del_plc_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_plc_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function save_plc_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_plc_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_mbus_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_mbus_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function del_mbus_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_mbus_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_mbus_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_mbus_mut";
	F.chn.value = chn_g;
	F.submit();
}


function save_mbus_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_mbus_cmd";
	F.chn.value = chn_g;
	F.submit();
}
function add_invance_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_invance_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function del_invance_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_invance_cmd";
	F.chn.value = chn_g;
	F.submit();
}

function add_invance_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_invance_mut";
	F.chn.value = chn_g;
	F.submit();
}

function save_invance_cmd_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_invance_cmd";
	F.chn.value = chn_g;
	F.submit();
}
function add_invance_mdbs_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_invance_mdbs_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}

function del_invance_mdbs_tcp_dev_submit(F, I)
{	
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_invance_mdbs_tcp_dev";
	F.del_value.value=I;
	F.chn.value = chn_g;
	F.submit();
}
function save_invance_mdbs_tcp_dev_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_invance_mdbs_tcp_dev";
	F.chn.value = chn_g;
	F.submit();
}
function add_iec_104_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_iec_104";
	F.chn.value = chn_g;
	F.submit();
}

function del_iec_104_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_iec_104";
	F.chn.value = chn_g;
	F.submit();
}

function add_iec_104_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_iec_104_mut";
	F.chn.value = chn_g;
	F.submit();
}


function save_iec_104_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_iec_104";
	F.chn.value = chn_g;
	F.submit();
}

function add_dlt645_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_dlt645";
	F.chn.value = chn_g;
	F.submit();
}

function del_dlt645_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_dlt645";
	F.chn.value = chn_g;
	F.submit();
}

function add_dlt645_mut_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_dlt645_mut";
	F.chn.value = chn_g;
	F.submit();
}


function save_dlt645_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_dlt645";
	F.chn.value = chn_g;
	F.submit();
}

function add_alarm_threshold_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_alarm_threshold";
	F.submit();
}
function del_alarm_threshold_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_alarm_threshold";
	F.submit();
}
function save_alarm_threshold_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_alarm_threshold";
	F.submit();
}
function oneclickclear_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "oneclickclear";
	F.submit();
	alert("One click cache clear succeeded��");
}
function opcua_create_data_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "opc_ua_data_create";
	F.submit();
}
function bacnet_scan_submit(F)
{
	
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "bacnet_scan";
	F.submit();
	
}
function add_custom_param_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_custom_param";
	F.chn.value = chn_g;
	F.submit();
}
function del_custom_param_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_custom_param";
	F.chn.value = chn_g;
	F.submit();
}
function save_custom_param_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "save_custom_param";
	F.chn.value = chn_g;
	F.submit();
}
function add_int_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_int";
	F.chn.value = chn_g;
	F.submit();
}

function del_int_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_int";
	F.chn.value = chn_g;
	F.submit();
}
function add_group_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "add_group";
	F.groupchn.value = chn_g;
	F.submit();
}

function del_group_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "del_group";
	F.groupchn.value = chn_g;
	F.submit();
}
function front_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "front_page";
	F.chn.value = chn_g;
	F.submit();
}


function next_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "next_page";
	F.chn.value = chn_g;
	F.submit();
}

function jump_submit(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "jmp_page";
	F.chn.value = chn_g;
	F.submit();
}

function show_interface_change(num)
{
	if(num=="1"||num=="2"||num=="3"||num=="4"||num=="5") {
		show_layer_ext(document.centercfg.chn, 'id_com', true);
		show_layer_ext(document.centercfg.chn, 'id_lan', false);
	} else {
		var id = document.getElementById("id_com");
		if(id==null) {
			console.log("id_com == null");
		}
		show_layer_ext(document.centercfg.chn, 'id_com', false);
		show_layer_ext(document.centercfg.chn, 'id_lan', true);
	}
}

function setTab(name,cursel,n){
	var i;
	for(i=1;i<=n;i++){
		var menu=document.getElementById(name+i);
		//var con=document.getElementById("con_"+name+"_"+i);
		if(menu==null) continue;
		menu.className=i==parseInt(cursel)?"hover":"";
		//con.style.display=i==cursel?"block":"none";
	}
}

function DatasvrSetTab(name,cursel,n){
	var i;
	for(i=1;i<=n;i++){
		var menu=document.getElementById(name+i);
		//var con=document.getElementById("con_"+name+"_"+i);
		if(menu==null) continue;
		menu.className=i==parseInt(cursel)?"hover":"";
		//con.style.display=i==cursel?"block":"none";
	}
}
function task_cfg_enable_v25(obj, state)
{
	show_layer_ext(obj, 'id_task_cfg', state);
}
function TaskSetTab(name,cursel){
	var i;
	for(i=1;i<=6;i++){
		var menu=document.getElementById(name+i);
		if(menu==null) continue;
		menu.className=i==parseInt(cursel)?"hover":"";
	}
}

function setTab_36(name,cursel,n, fullswitch){
	var i;
	//for(i=1;i<=n;i++){
		var menu=document.getElementById(name+1);
		//var con=document.getElementById("con_"+name+"_"+i);
		menu.className=1==parseInt(cursel)?"hover":"";
		//con.style.display=i==cursel?"block":"none";

		menu=document.getElementById(name+6);
		menu.className=6==parseInt(cursel)?"hover":"";

		if(fullswitch=="1") {
			menu=document.getElementById(name+7);
			menu.className=7==parseInt(cursel)?"hover":"";
		}
	//}
}

function setTab_ipq4019(name,cursel,n){
	var i;
	//for(i=1;i<=n;i++){
		var menu=document.getElementById(name+1);
		//var con=document.getElementById("con_"+name+"_"+i);
		menu.className=1==parseInt(cursel)?"hover":"";
		//con.style.display=i==cursel?"block":"none";

		menu=document.getElementById(name+6);
		menu.className=6==parseInt(cursel)?"hover":"";

		menu=document.getElementById(name+7);
		menu.className=7==parseInt(cursel)?"hover":"";
		
		menu=document.getElementById(name+8);
		menu.className=8==parseInt(cursel)?"hover":"";
		
		menu=document.getElementById(name+9);
		menu.className=9==parseInt(cursel)?"hover":"";
	//}
}

function setTab_26tb(name,cursel,n, fullswitch){
	var menu=document.getElementById(name+1);
	menu.className=1==parseInt(cursel)?"hover":"";

	menu=document.getElementById(name+2);
	menu.className=2==parseInt(cursel)?"hover":"";

	menu=document.getElementById(name+3);
	menu.className=3==parseInt(cursel)?"hover":"";

	menu=document.getElementById(name+4);
	menu.className=4==parseInt(cursel)?"hover":"";

	menu=document.getElementById(name+6);
	menu.className=6==parseInt(cursel)?"hover":"";

	if(fullswitch=="1") {
		menu=document.getElementById(name+7);
		menu.className=7==parseInt(cursel)?"hover":"";
	}
}
function setTab1(name,cursel,n1,n6,n7,n8,n9)
{
	var menu1=document.getElementById(name+n1);
	menu1.className=n1==parseInt(cursel)?"hover":"";
	
	var menu6=document.getElementById(name+n6);
	menu6.className=n6==parseInt(cursel)?"hover":"";
	
	var menu7=document.getElementById(name+n7);
	menu7.className=n7==parseInt(cursel)?"hover":"";
	
	var menu8=document.getElementById(name+n8);
	menu8.className=n8==parseInt(cursel)?"hover":"";
	
	var menu9=document.getElementById(name+n9);
	menu9.className=n9==parseInt(cursel)?"hover":"";
}

function setTab11(name,cursel,n11){
	var menu11=document.getElementById(name+n11);
	menu11.className=n11==parseInt(cursel)?"hover":"";
}

function openTab(F,name){
	document.centercfg.change_action.value="gozila_cgi";
	document.centercfg.chn.value = name;
	
	document.centercfg.submit_type.value = "intsel_change";
	console.log("submit chn=%s", name);
	document.centercfg.submit();
}
function openGroupTab(F,name){
	document.centercfg.change_action.value="gozila_cgi";
	document.centercfg.groupchn.value = name;
	
	document.centercfg.submit_type.value = "intsel_group_change";
	console.log("submit groupchn=%s", name);
	document.centercfg.submit();
}

function intsel_change(num,F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "intsel_change";
	F.chn.value = chn_g;
	F.submit();
}

function Datasvr_openTab(F,name){
	document.centercfg.change_action.value="gozila_cgi";
	document.centercfg.datasvrchn.value = name;
	
	document.centercfg.submit_type.value = "datasvr_change";
	console.log("submit chn=%s", name);
	document.centercfg.submit();
}

function Task_openTab(F,name){
	document.centercfg.change_action.value="gozila_cgi";
	console.log("submit chn=%s", name);
	document.centercfg.taskchn.value = name;
	
	document.centercfg.submit_type.value = "task_change";
	document.centercfg.submit();
}
function centercfg_save(F)
{
	F.change_action.value="gozila_cgi";
	F.submit_type.value = "centercfg_save";
	F.chn.value = chn_g;
	if(F.datasvrchn!=null)
		F.datasvrchn.value = datasvrchn_g;

	if(F.taskchn!=null)
		F.taskchn.value = taskchn_g;
	F.submit();
}

var request;
var argm;
var cur_portid;

function show_process()
 {
            if (request.readyState < 4 || request.status != 200) {
                return;
            }

            console.log("responseText=%s", request.responseText);

	    if(request.responseText=="OK") {
			
	    }
	    else {
          	  alert(smtgw.dataid_exist);
	   
	          document.getElementById(cur_portid).value="invalid";
	    }
            

}


function get_msg(idarg)
{
	 var url;
        if (window.XMLHttpRequest) {
            request = new XMLHttpRequest();
        }
        if (window.ActiveXObject) {
            request = new ActiveXObject("Microsoft.XMLHTTP");
        }

        var data="writecmd="+idarg;
    
        url="smtgw_write_rgst.cgi";
        request.open("post", url, true);
        console.log("url=%s", url);
        request.onreadystatechange = show_process;
        
	 request.send(data);
	
}


function s7_200_ppi_write_data(F,rgstype,addr,num)
{
	var cmdstr;
	console.log("rgstpe:%s, addr:%s, chn:%s", rgstype, addr, num);
        var word = prompt("Please enter a numerical value","");
        if(word){
        	cmdstr = num;
        	cmdstr += " ";
		cmdstr += rgstype;
		cmdstr += " ";
		cmdstr += addr;
		cmdstr += " ";
		cmdstr += word;
		
		console.log("cmdsrt:%s", cmdstr);
		get_msg(cmdstr);
         }
}


function plc_get_msg(idarg)
{
	 var url;
        if (window.XMLHttpRequest) {
            request = new XMLHttpRequest();
        }
        if (window.ActiveXObject) {
            request = new ActiveXObject("Microsoft.XMLHTTP");
        }

        var data="writecmd="+idarg;
    
        url="plc_write_rgst.cgi";
        request.open("post", url, true);
        console.log("url=%s", url);
        request.onreadystatechange = show_process;
        
	 request.send(data);
	
}


function plc_write_data(chn, plc_proto, plcaddr, datetype, rgstype,addr)
{
	var cmdstr;
	//console.log("rgstpe:%s, addr:%s, chn:%s", rgstype, addr, chn);
        var word = prompt("Please enter a numerical value","");
        if(word){
        	cmdstr = chn;
        	cmdstr += " ";
             cmdstr += plc_proto;
        	cmdstr += " ";
            	cmdstr += plcaddr;
        	cmdstr += " ";
        	cmdstr += datetype;
        	cmdstr += " ";
		cmdstr += rgstype;
		cmdstr += " ";
		cmdstr += addr;
		cmdstr += " ";
		cmdstr += word;
		
		console.log("send cmdsrt:%s", cmdstr);
		plc_get_msg(cmdstr);
         }
}

function plc_check_dataid(portidx)
{
	var portid ="portid"+portidx;
	var val = document.getElementById(portid).value;
	cur_portid = portid;
	console.log("send val.length:%d, portid=%s, idx:%s", val.length, portid, portidx);
	var cmdstr;
	if(val.length==0) {
		
	}
	else {
		cmdstr = val;
		plc_get_msg(cmdstr);
	}
}

function iec_write_data(chn)
{
	 var url;
        if (window.XMLHttpRequest) {
            request = new XMLHttpRequest();
        }
        if (window.ActiveXObject) {
            request = new ActiveXObject("Microsoft.XMLHTTP");
        }

        var idarg;
        idarg = chn;
        idarg+=",";
        idarg += document.centercfg.iecdevaddr.value;
        idarg +=",";
	 idarg += document.centercfg.iecdatatype.value;
	 idarg +=",";
	 idarg += document.centercfg.data_type.value;
	 idarg +=",";
	 idarg += document.centercfg.data_value.value;
	 
        var data="iec_write="+idarg;
    
        url="iec_write.cgi";
        request.open("post", url, true);
        console.log("url=%s", url);
        console.log("cmdstr=%s", idarg);
        request.onreadystatechange = show_process;
        
	 request.send(data);
}

var set_page_idx_arg = 0;
var set_page_idx_type = 0;

var pqmtc_set_page_idx_arg = 0;
var pqmtc_set_page_idx_type = 0;

function page_idx_process()
{
	  if (request.readyState < 4 || request.status != 200) {
                return;
         }

	 var str = request.responseText;
	  
        console.log("responseText=%s", str);
		
	 var arr = str.split(',');
	var index_start = parseInt(arr[0])-1;
	var index_end = parseInt(arr[1])-1;
	 console.log("index_start=%s, index_end=%s", index_start, index_end);
	var devtype= document.getElementById("devtype").value;
	console.log("devtype=%s", devtype);

	var idxstr;
	if(set_page_idx_type==0) {
		if(devtype=="0"||devtype=="12"||devtype=="32"||devtype==PLC_TYPE_MODBUS_ASCII) {
			idxstr = "idx_";
		}
		else if(devtype=="40") {
			idxstr="idx_opcua_";
		}
		else if(devtype==PLC_TYPE_CJT188) 
		{
			idxstr="idx_mbus_";
		}
		else if(devtype=="8"||devtype=="9") {
			idxstr="idx_dlt645_";
		}
		else {
			idxstr="idx_plc_";
		}
	
		
	}
	else {
		if(devtype=="0"||devtype=="12"||devtype==PLC_TYPE_MODBUS_ASCII) {
			idxstr = "mdbs_enb";
		}
		else if(devtype=="40") {
			idxstr="opcua_enb";
		}
		else if(devtype==PLC_TYPE_CJT188) 
		{
			idxstr="mbus_enb";
		}
		else if(devtype=="8"||devtype=="9") {
			idxstr="dlt645_enb";
		}
		else if(devtype=="63") {
			idxstr="pqmtc_enb";
		}
		else {
			idxstr="plc_enb";
		}
		
		
	}
	var i;
	
	for(i=index_start;i<=index_end;i++) {
	      var idx=idxstr+i;
	      var myElement = document.getElementById(idx);
	      if(set_page_idx_arg==1) {
	      		myElement.checked=true;
	      	}else if(set_page_idx_arg==2) {
	      		myElement.checked=false;
	      	}else if(set_page_idx_arg==3){
	      		myElement.checked=!myElement.checked;
	      	}
   	 }
}

function pqmtc_page_idx_process()
{
	  if (request.readyState < 4 || request.status != 200) {
                return;
         }

	 var str = request.responseText;
	  
        console.log("responseText=%s", str);
		
	 var arr = str.split(',');
	var index_start = 0;
	var index_end = 64;
	 console.log("index_start=%s, index_end=%s", index_start, index_end);
	var devtype= document.getElementById("devtype").value;
	console.log("devtype=%s", devtype);

	var idxstr;
	
		if(devtype=="63") {
			idxstr="pqmtc_enb";
		}
		
		
	var i;
	
	for(i=index_start;i<=index_end;i++) {
	      var idx=idxstr+i;
	      var myElement = document.getElementById(idx);
	      if(pqmtc_set_page_idx_arg==1) {
	      		myElement.checked=true;
	      	}else if(pqmtc_set_page_idx_arg==2) {
	      		myElement.checked=false;
	      	}else if(pqmtc_set_page_idx_arg==3){
	      		myElement.checked=!myElement.checked;
	      	}
   	 }
}

function get_page_idx()
{
	 var url;
        if (window.XMLHttpRequest) {
            request = new XMLHttpRequest();
        }
        if (window.ActiveXObject) {
            request = new ActiveXObject("Microsoft.XMLHTTP");
        }

        var data="get_page_index";
    
        url="get_page_index.cgi";
        request.open("post", url, true);
        console.log("url=%s", url);
        request.onreadystatechange = page_idx_process;
        
	 request.send(data);
	
}

function pqmtc_get_page_idx()
{
	 var url;
        if (window.XMLHttpRequest) {
            request = new XMLHttpRequest();
        }
        if (window.ActiveXObject) {
            request = new ActiveXObject("Microsoft.XMLHTTP");
        }

        var data="get_pqmtc_page_index";
    
        url="get_pqmtc_page_index.cgi";
        request.open("post", url, true);
        console.log("url=%s", url);
        request.onreadystatechange = pqmtc_page_idx_process;
        
	 request.send(data);
	
}

function selall()
{
	set_page_idx_arg = 1;
	set_page_idx_type = 0;
	get_page_idx();

}

function selnone()
{
	set_page_idx_arg = 2;
	set_page_idx_type = 0;
	get_page_idx();

}

function selres()
{
	set_page_idx_arg = 3;
	set_page_idx_type = 0;
	get_page_idx();

}

function checkboxOnclick(checkbox)
{
	
	set_page_idx_type = 1;
	if(checkbox.checked == true) {
		set_page_idx_arg = 1;
		get_page_idx();
	}else {
		set_page_idx_arg = 2;
		get_page_idx();
	}
}

function pqmtc_checkboxOnclick(checkbox)
{
	
	pqmtc_set_page_idx_type = 1;
	if(checkbox.checked == true) {
		pqmtc_set_page_idx_arg = 1;
		pqmtc_get_page_idx();
	}else {
		pqmtc_set_page_idx_arg = 2;
		pqmtc_get_page_idx();
	}
}
