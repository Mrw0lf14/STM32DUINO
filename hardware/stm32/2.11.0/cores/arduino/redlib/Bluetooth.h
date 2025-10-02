#ifndef BLUETOOTH_H
#define BLUETOOTH_H

	#include <Arduino.h>
	
	#define DEFAULT_NAME            "REDX BT module"
	#define DEFAULT_PASS            "88888888"
	#define DEFAULT_SLAVE_NAME		"Slave BT module"
	#define DEFAULT_ROLE			SLAVE

	#define BT_SERIAL_PORT			Serial3
	#define BT_SERIAL_BAUDRATE		115200
	#define BT_PREFIX_LEN			3
	#define BT_POSTFIX_LEN			2
	#define BT_MAX_MSG_LEN			512
	#define BT_RAW_BYTES_MSG_LEN	2
	#define BT_COMMON_LEN			BT_PREFIX_LEN + BT_MAX_MSG_LEN + BT_POSTFIX_LEN + BT_RAW_BYTES_MSG_LEN
	#define ANSWER_WAIT_CNT			20000000

	typedef std::function<void(void)> callback_function_t;
	
	typedef enum{
		UNKNOWN_MODE,
		COMMAND_MODE,
		DATA_MODE,
		RAW_BYTES_MODE
	} ttyMode;
	
	typedef enum{
		SLAVE,
		MASTER
	} btRole;
	
	typedef ttyMode msgType;
	
	class TTYInterface{
		public:
			TTYInterface();
			void append_byte(byte b);
			void check_msg(void);
			void set_user_callback(callback_function_t cb);
			volatile ttyMode mode;
			String data;
			byte data_buf[BT_MAX_MSG_LEN];
			volatile uint16_t data_len;
			void set_wait_answer_state(bool state);
			bool get_wait_answer_state(void);
			String answer;
			String get_answer(void);
		private:
			byte msg[BT_COMMON_LEN];
			volatile int msg_pos;
			volatile uint16_t raw_msg_len;
			callback_function_t user_callback;
			volatile byte acc_byte;
			volatile byte pre_acc_byte;
			String command;
			String argument;			
			void process_msg(void);
			void process_command(void);
			void clear_msg(void);
			void extract_cmd_arg(String cmd_plus_arg);
			volatile bool wait_answer;
	};
	
	class BT{
		public:
			BT();
			TTYInterface ttyif;
			msgType get_msg_type(void);
			String get_data(void);
			byte * get_raw_data(void);
			uint16_t get_raw_data_len(void);
			void set_slave_name(String name);
			void set_callback(callback_function_t cb);
			void begin(void);
			void init(String name, String password, btRole role);
			String send_cmd(String cmd, String arg);
			String send_cmd(String cmd);
			void send_data(String data);
			void send_raw_data(byte * buf, uint16_t len);
			void set_connected_state(bool state);
			bool get_connected_state(void);
		private:
			String name;
			String password;
			btRole role;
			String slave_name;
			
			volatile bool connected;
			HardwareTimer * timer;
			volatile msgType type;
			void send_pass_role_name(void);
			String send_string(String str);
	};
	
	extern BT bt_module;
	
#endif	//BLUETOOTH_H