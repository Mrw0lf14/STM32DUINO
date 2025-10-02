#include "Bluetooth.h"

BT bt_module;
static bool blink;

TTYInterface::TTYInterface(){
	this->msg_pos = 0;
	this->acc_byte = 0;
	this->pre_acc_byte = 0;
	this->raw_msg_len = 0;
	this->user_callback = NULL;
	this->mode = UNKNOWN_MODE;
	this->wait_answer = false;
	this->answer = "";
	this->clear_msg();
}

void TTYInterface::append_byte(byte b){
	this->pre_acc_byte = this->acc_byte;
	this->acc_byte = b;
	if (msg_pos < BT_COMMON_LEN){
		this->msg[this->msg_pos++] = this->acc_byte;
	}
}

void TTYInterface::check_msg(){
	if (((this->pre_acc_byte == '\r') && (this->acc_byte == '\n')) || ((this->pre_acc_byte == '\n') && (this->acc_byte == '\r'))){	
		if (this->msg[0] == '$'){
			if (this->msg[1] == 'C'){
				this->mode = COMMAND_MODE;
			}
			else if (this->msg[1] == 'D'){
				this->mode = DATA_MODE;
			}
			else if (this->msg[1] == 'B'){
				this->mode = RAW_BYTES_MODE;
			}
			else{
				this->mode = UNKNOWN_MODE;
				this->msg_pos = 0;
				return;
			}
			
			if ((this->mode == DATA_MODE) || (this->mode == COMMAND_MODE)){
				if (this->msg[this->msg_pos - 1] == 127){ //BACKSPACE
					this->msg_pos -= 2;
					if (this->msg_pos < 0){
					  this->msg_pos = 0;
					}
				}
			}
			
			this->process_msg();
		}
		else{
			if (this->wait_answer){
				this->answer = "";
				for (int i = 0; i < msg_pos - 2; i++){
					this->answer += (char)this->msg[i];
				}
				this->wait_answer = false;
			}
			this->msg_pos = 0;
		}
	}
}

void TTYInterface::set_wait_answer_state(bool state){
	this->wait_answer = state;
}

bool TTYInterface::get_wait_answer_state(){
	return this->wait_answer;
}

String TTYInterface::get_answer(){
	return this->answer;
}

void TTYInterface::process_msg(){
	String tmp = "";
	if (this->mode == DATA_MODE){
		this->data = "";
		for (int i = 3; i < (this->msg_pos - BT_POSTFIX_LEN); i++){
			data += (char)this->msg[i];
		}
		data.trim();
		this->clear_msg();
		this->msg_pos = 0;
		
		if (this->user_callback){
			this->user_callback();
		}
	}
	else if (this->mode == RAW_BYTES_MODE){
		if (this->msg_pos > 5){
			this->raw_msg_len = (this->msg[3] | (this->msg[4] << 8));
			if (this->raw_msg_len == (this->msg_pos - BT_RAW_BYTES_MSG_LEN - BT_PREFIX_LEN - BT_POSTFIX_LEN)){
				//Received raw_msg_len bytes
				if (this->raw_msg_len > BT_MAX_MSG_LEN){
					this->raw_msg_len = BT_MAX_MSG_LEN;
				}
				this->data_len = this->raw_msg_len;
				for (int i = 0; i < BT_MAX_MSG_LEN; i++){
					this->data_buf[i] = 0;
				}
				for (int i = 0; i < this->data_len; i++){
					this->data_buf[i] = this->msg[i + 5];
				}
				this->clear_msg();
				this->msg_pos = 0;
				
				if (this->user_callback){
					this->user_callback();
				}
			}
			else if (this->raw_msg_len < (this->msg_pos - BT_RAW_BYTES_MSG_LEN - BT_PREFIX_LEN - BT_POSTFIX_LEN)){
				this->clear_msg();
				this->msg_pos = 0;
			}
		}
	}
	else if (this->mode == COMMAND_MODE){
		for (int i = 3; i < (this->msg_pos - BT_POSTFIX_LEN); i++){
			tmp += (char)this->msg[i];
		}
		tmp.trim();
		this->extract_cmd_arg(tmp);
		this->process_command();
		this->clear_msg();
		this->msg_pos = 0;
	}
}

void TTYInterface::set_user_callback(callback_function_t cb){
	this->user_callback = cb;
}

void TTYInterface::clear_msg(){
	for (int i = 0; i < BT_COMMON_LEN; i++){
		this->msg[i] = 0;
	}
}

void TTYInterface::extract_cmd_arg(String cmd_plus_arg){
  int space = cmd_plus_arg.indexOf(" ");
  
  this->command = "";
  this->argument = "";

  if (space != -1){
    this->argument = cmd_plus_arg.substring(space, cmd_plus_arg.length());
    this->argument.trim();
    this->command = cmd_plus_arg.substring(0, space);
  }
  else{
    this->command = cmd_plus_arg;
  }
}

void TTYInterface::process_command(){
	if (this->command == "SET_STATE"){
		if (this->argument == "DISCONNECTED"){
			bt_module.set_connected_state(false);
		}
		else if (this->argument == "CONNECTED"){
			bt_module.set_connected_state(true);
		}
		else if (this->argument == "NEED_INIT"){
			bt_module.set_connected_state(false);
		}
	}
}

void timer_callback(){
	if (blink){
		if (bt_module.get_connected_state()){
			digitalWrite(LED1, LOW);
		}
		else{
			digitalWrite(LED1, !digitalRead(LED1));
		}
	}
}

BT::BT(){
	this->name = DEFAULT_NAME;
	this->password = DEFAULT_PASS;
	this->role = DEFAULT_ROLE;
	this->slave_name = DEFAULT_SLAVE_NAME;
	this->connected = false;
	
	pinMode(LED1, OUTPUT);
	
	blink = false;
	this->timer = new HardwareTimer(TIM2);
	this->timer->setPrescaleFactor(timer->getTimerClkFreq() / 1000);
	this->timer->setCount(0);
	this->timer->setOverflow(200);
	this->timer->attachInterrupt(timer_callback);
	this->timer->setPreloadEnable(false);
	this->timer->resume();
}

msgType BT::get_msg_type(){
	return this->ttyif.mode;
}

String BT::get_data(){
	return this->ttyif.data;
}

byte * BT::get_raw_data(){
	return this->ttyif.data_buf;
}

uint16_t BT::get_raw_data_len(){
	return this->ttyif.data_len;
}

void BT::set_callback(callback_function_t cb){
	this->ttyif.set_user_callback(cb);
}

void tty_callback(){
	bt_module.ttyif.append_byte(BT_SERIAL_PORT.read());
	bt_module.ttyif.check_msg();
}

void BT::init(String name, String password, btRole role){
	BT_SERIAL_PORT.begin(BT_SERIAL_BAUDRATE, tty_callback);
	this->name = name;
	this->password = password;
	this->role = role;
	blink = true;
	this->send_pass_role_name();
}

String BT::send_string(String str){
	uint32_t wait_cnt = ANSWER_WAIT_CNT;
	this->ttyif.set_wait_answer_state(true);
	
	BT_SERIAL_PORT.print(str);
	
	while(this->ttyif.get_wait_answer_state()){
		if (wait_cnt-- == 0){
			this->ttyif.set_wait_answer_state(false);
			return "";
		}
	}
	return this->ttyif.get_answer();
}

String BT::send_cmd(String cmd, String arg){
	return this->send_string("$C " + cmd + " " + arg + "\r\n");
}

String BT::send_cmd(String cmd){
	return this->send_string("$C " + cmd + "\r\n");
}

void BT::send_pass_role_name(){
	String tmp = this->send_cmd("FLUSH_RX_BUFFER");
	tmp = this->send_cmd("RESTART");
	delay(3000);
	this->send_cmd("FLUSH_RX_BUFFER");
	tmp = this->send_cmd("SET_ROLE", this->role == SLAVE? "SLAVE": "MASTER");
	tmp = this->send_cmd("SET_NAME", this->name);
	tmp = this->send_cmd("SET_PASS", this->password);
}

void BT::send_data(String data){
	if (this->connected){
		BT_SERIAL_PORT.print("$D " + data + "\r\n");
	}
}

void BT::send_raw_data(byte * buf, uint16_t len){
	if (this->connected){
		if (len > BT_MAX_MSG_LEN){
			len = BT_MAX_MSG_LEN;
		}
		BT_SERIAL_PORT.print("$B ");
		BT_SERIAL_PORT.write((uint8_t)(len));
		BT_SERIAL_PORT.write((uint8_t)(len >> 8));
		BT_SERIAL_PORT.write(buf, len);
		BT_SERIAL_PORT.print("\r\n");
	}
}

void BT::set_slave_name(String name){
	this->slave_name = name;
	String tmp = this->send_cmd("SET_SLAVE_NAME", this->slave_name);
}

void BT::begin(){
	String tmp = this->send_cmd("ENABLE_BT", "1");
}

void BT::set_connected_state(bool state){
	this->connected = state;
}

bool BT::get_connected_state(){
	return this->connected;
}
