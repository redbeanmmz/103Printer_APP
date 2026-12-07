#ifndef _BT_HCI_H_
#define _BT_HCI_H_

#ifdef __cplusplus
extern "C"
{
#endif

#define ADV_MIN_INTERVAL        0x0020
#define ADV_MAX_INTERVAL        0x4000

#define SCAN_MIN_INTERVAL       0x0004
#define SCAN_MAX_INTERVAL       0x4000


/*Minimum value for the connection interval, unit was 1.25ms*/
#define CONN_MIN_INTERVAL       0x0006

/*Maximum value for the connection interval, unit was 1.25ms*/
#define CONN_MAX_INTERVAL       0x0c80

#define CONN_MAX_LATENCY        0x01F3


//HCI link control commands, ogf is defined as 0x01
enum HCI_LINK_CONTROL_COMMANDS
{
    HCI_INQUIRY                                         =0x0401,
    HCI_INQUIRY_CANCEL                                  =0x0402,
    HCI_PERIODIC_INQUIRY_MODE                           =0x0403,
    HCI_EXIT_PERIODIC_INQUIRY_MODE                      =0x0404,
    HCI_CREATE_CONNECTION                               =0x0405,
    HCI_DISCONNECT                                      =0x0406,
    HCI_CREATE_CONNECTION_CANCEL                        =0x0408,
    HCI_ACCEPT_CONNECTION_REQUEST                       =0x0409,
    HCI_REJECT_CONNECTION_REQEUST                       =0x040A,
    HCI_LINK_KEY_REQUEST_REPLY                          =0x040B,
    HCI_LINK_KEY_REQUEST_NEGATIVE_REPLY                 =0x040C,
    HCI_PIN_CODE_REQUEST_REPLY                          =0x040D,
    HCI_PIN_CODE_REQUEST_NEGATIVE_REPLY                 =0x040E,
    HCI_CHANGE_CONNECTION_PACKET_TYPE                   =0x040F,
    HCI_AUTHENTICATION_REQUESTED                        =0x0411,
    HCI_SET_CONNECTION_ENCRYPTION                       =0x0413,
    HCI_CHANGE_CONNECTION_LINK_KEY                      =0x0415,
    HCI_MASTER_LINK_KEY                                 =0x0417,
    HCI_REMOTE_NAME_REQUEST                             =0x0419,
    HCI_REMOTE_NAME_REQUEST_CANCEL                      =0x041A,
    HCI_READ_REMOTE_SUPPORTED_FEATURES                  =0x041B,
    HCI_READ_REMOTE_EXTENDED_FEATURES                   =0x041C,
    HCI_READ_REMOTE_VERSION_INFOMATION                  =0x041D,
    HCI_READ_CLOCK_OFFSET                               =0x041F,
    HCI_READ_LMP_HANDLE                                 =0x0420,
    HCI_SETUP_SYNCHRONOUS_CONNECTION                    =0x0428,
    HCI_ACCEPT_SYNCHRONOUS_CONNECTION_REQUEST           =0x0429,
    HCI_REJECT_SYNCHRONOUS_CONNECTION_REQUEST           =0x042A,
    HCI_IO_CAPABILITY_REQUEST_REPLY                     =0x042B,
    HCI_USER_CONFIRMATION_REQUEST_REPLY                 =0x042C,
    HCI_USER_CONFIRMATION_REQUEST_NEGATIV_EREPLY        =0x042D,
    HCI_USER_PASSKEY_REQUEST_REPLY                      =0x042E,
    HCI_USER_PASSKEY_REQUEST_NEGATIVE_REPLY             =0x042F,
    HCI_REMOTE_OOB_DATA_REQUEST_REPLY                   =0x0430,
    HCI_REMOTE_OOB_DATA_REQUEST_NEGATIVE_REPLY          =0x0433,
    HCI_IO_CAPABILITY_REQUEST_NEGATIVE_REPLY            =0x0434,
    HCI_CREATE_PHYSICAL_LINK                            =0x0435,
    HCI_ACCEPT_PHYSICAL_LINK                            =0x0436,
    HCI_DISCONNECTPHYSICALLINK                          =0x0437,
    HCI_CREATE_LOGICAL_LINK                             =0x0438,
    HCI_ACCEPT_LOGICAL_LINK                             =0x0439,
    HCI_DISCONNECT_LOGICAL_LINK	                        =0x043A,
    HCI_LOGICAL_LINK_CANCEL                             =0x043B,
    HCI_FLOW_SPEC_MODIFY                                =0x043C,
    HCI_ENHANCED_SETUP_SYNCHRONOUS_CONNECTION           =0x043D,
    HCI_ENHANCED_ACCEPT_SYNCHRONOUS_CONNECTION_REQUEST  =0x043E,
    HCI_TRUNCATED_PAGE                                  =0x043F,
    HCI_TRUNCATED_PAGE_CANCEL                           =0x0440,
    HCI_SET_CONNECTIONLESS_SLAVE_BROADCAST              =0x0441,
    HCI_SET_CONNECTIONLESS_SLAVE_BROADCAST_RECEIVE      =0x0442,
    HCI_START_SYNCHRONIZATION_TRAIN                     =0x0443,
    HCI_RECEIVE_SYNCHRONIZATION_TRAIN                   =0x0444,
    HCI_REMOTE_OOB_EXTENDED_DATA_REQUEST_REPLY          =0x0445

};

//HCI link policy commands, ogf is defined as 0x02
enum HCI_LINK_POLICY_COMMANDS
{
    HCI_HOLD_MODE                                       =0x0801,
    HCI_SNIFF_MODE                                      =0x0803,
    HCI_EXIT_SNIFF_MODE                                 =0x0804,
    HCI_QOS_SETUP                                       =0x0807,
    HCI_ROLE_DISCOVERY                                  =0x0809,
    HCI_SWITCH_ROLE                                     =0x080B,
    HCI_READ_LINK_POLICY_SETTINGS                       =0x080C,
    HCI_WRITE_LINK_POLICY_SETTINGS                      =0x080D,
    HCI_READ_DEFAULT_LINK_POLICY_SETTINGS               =0x080E,
    HCI_WRITE_DEFAULT_LINK_POLICY_SETTINGS              =0x080F,
    HCI_FLOW_SPECIFICATION                              =0x0810,
    HCI_SNIFF_SUBRATING                                 =0x0811
};

//HCI controller and baseband commands, ogf is defined as 0x03
enum HCI_CONTROLLER_BASEBAND_COMMANDS
{
    HCI_SET_EVENT_MASK                                  =0x0C01,
    HCI_RESET                                           =0x0C03,
    HCI_SET_EVENT_FILTER                                =0x0C05,
    HCI_FLUSH                                           =0x0C08,
    HCI_READ_PIN_TYPE                                   =0x0C09,
    HCI_WRITE_PIN_TYPE                                  =0x0C0A,
    HCI_CREATE_NEW_UNIT_KEY                             =0x0C0B,
    HCI_READ_STORED_LINKKEY                             =0x0C0D,
    HCI_WRITE_STORED_LINKKEY                            =0x0C11,
    HCI_DELETE_STORED_LINKKEY                           =0x0C12,
    HCI_CHANGE_LOCAL_NAME                               =0x0C13,
    HCI_READ_LOCAL_NAME                                 =0x0C14,
    HCI_READ_CONNECTION_ACCEPT_TIMEOUT                  =0x0C15,
    HCI_WRITE_CONNECTION_ACCEPT_TIMEOUT                 =0x0C16,
    HCI_READ_PAGE_TIMEOUT                               =0x0C17,
    HCI_WRITE_PAGE_TIMEOUT                              =0x0C18,
    HCI_READ_SCAN_ENABLE                                =0x0C19,
    HCI_WRITE_SCAN_ENABLE                               =0x0C1A,
    HCI_READ_PAGE_SCAN_ACTIVITY	                        =0x0C1B,
    HCI_WRITE_PAGE_SCAN_ACTIVITY                        =0x0C1C,
    HCI_READ_INQUIRY_SCAN_ACTIVITY                      =0x0C1D,
    HCI_WRITE_INQUIRY_SCAN_ACTIVITY                     =0x0C1E,
    HCI_READ_AUTHENTICATION_ENABLE                      =0x0C1F,
    HCI_WRITE_AUTHENTICATION_ENABLE                     =0x0C20,
    HCI_READ_CLASS_OF_DEVICE                            =0x0C23,
    HCI_WRITE_CLASS_OF_DEVICE                           =0x0C24,
    HCI_READ_VOICE_SETTING                              =0x0C25,
    HCI_WRITE_VOICE_SETTING                             =0x0C26,
    HCI_READ_AUTOMATIC_FLUSH_TIMEOUT                    =0x0C27,
    HCI_WRITE_AUTOMATIC_FLUSH_TIMEOUT                   =0x0C28,
    HCI_READ_NUM_BROADCAST_RETRANSMISSIONS              =0x0C29,
    HCI_WRITE_NUM_BROADCAST_RETRANSMISSIONS             =0x0C2A,
    HCI_READ_HOLD_MODE_ACTIVITY                         =0x0C2B,
    HCI_WRITE_HOLD_MODE_ACTIVITY                        =0x0C2C,
    HCI_READ_TRANSMIT_POWER_LEVEL                       =0x0C2D,
    HCI_READ_SCO_FLOW_CONTROL_ENABLE                    =0x0C2E,
    HCI_WRITE_SCO_FLOW_CONTROL_ENABLE                   =0x0C2F,
    HCI_SET_CONTROLLER_TO_HOST_FLOW_CONTROL             =0x0C31,
    HCI_HOST_BUFFER_SIZE                                =0x0C33,
    HCI_HOST_NUMBER_OF_COMPLETED_PACKETS                =0x0C35,
    HCI_READ_LINK_SUPERVISION_TIMEOUT                   =0x0C36,
    HCI_WRITE_LINK_SUPERVISION_TIMEOUT                  =0x0C37,
    HCI_READ_NUMBER_OF_SUPPORTED_IAC                    =0x0C38,
    HCI_READ_CURRENT_IAC_LAP                            =0x0C39,
    HCI_WRITE_CURRENT_IAC_LAP                           =0x0C3A,
    HCI_SET_AFH_HOST_CHANNEL_CLASSIFICATION             =0x0C3F,
    HCI_READ_INQUIRY_SCAN_TYPE                          =0x0C42,
    HCI_WRITE_INQUIRY_SCAN_TYPE                         =0x0C43,
    HCI_READ_INQUIRY_MODE                               =0x0C44,
    HCI_WRITE_INQUIRY_MODE                              =0x0C45,
    HCI_READ_PAGE_SCAN_TYPE                             =0x0C46,
    HCI_WRITE_PAGE_SCAN_TYPE                            =0x0C47,
    HCI_READ_AFH_CHANNEL_ASSESSMENT_MODE                =0x0C48,
    HCI_WRITE_AFH_CHANNEL_ASSESSMENT_MODE               =0x0C49,
    HCI_READ_EXTENDED_INQUIRY_RESPONSE                  =0x0C51,
    HCI_WRITE_EXTENDED_INQUIRY_RESPONSE                 =0x0C52,
    HCI_REFRESH_ENCRYPTION_KEY                          =0x0C53,
    HCI_READ_SIMPLE_PAIRING_MODE                        =0x0C55,
    HCI_WRITE_SIMPLE_PAIRING_MODE                       =0x0C56,
    HCI_READ_LOCAL_OOB_DATA                             =0x0C57,
    HCI_READ_INQUIRY_RSP_TRANSMIT_POWER_LEVEL           =0x0C58,
    HCI_WRITE_INQUIRY_TRANSMIT_POWER_LEVEL              =0x0C59,
    HCI_READ_DEFAULT_ERRONEOUS_DATA_REPORTING           =0x0C5A,
    HCI_WRITE_DEFAULT_ERRONEOUS_DATA_REPORTING          =0x0C5B,
    HCI_ENHANCED_FLUSH                                  =0x0C5F,
    HCI_SEND_KEYPRESS_NOTIFICATION                      =0x0C60,
    HCI_READ_LOGICAL_LINK_ACCEPT_TIMEOUT                =0x0C61,
    HCI_WRITE_LOGICAL_LINK_ACCEPT_TIMEOUT               =0x0C62,
    HCI_SET_EVENT_MASK_PAGE_2                           =0x0C63,
    HCI_READ_LOCATION_DATA                              =0x0C64,
    HCI_WRITE_LOCATION_DATA                             =0x0C65,
    HCI_READ_FLOW_CONTROL_MODE                          =0x0C66,
    HCI_WRITE_FLOW_CONTROL_MODE                         =0x0C67,
    HCI_READ_ENHANCED_TRANSMIT_POWER_LEVEL              =0x0C68,
    HCI_READ_BEST_EFFORT_FLUSH_TIMEOUT                  =0x0C69,
    HCI_WRITE_BEST_EFFORT_FLUSH_TIMEOUT                 =0x0C6A,
    HCI_SHORT_RANGE_MODE                                =0x0C6B,
    HCI_READ_LE_HOST_SUPPORT                            =0x0C6C,
    HCI_WRITE_LE_HOST_SUPPORT                           =0x0C6D,
    HCI_SET_MWS_CHANNEL_PARAMETERS                      =0x0C6E,
    HCI_SET_EXTERNAL_FRAME_CONFIGURATION                =0x0C6F,
    HCI_SET_MWS_SIGNALING                               =0x0C70,
    HCI_SET_MWS_TRANSPORT_LAYER                         =0x0C71,
    HCI_SET_MWS_SCAN_FREQUENCY_TABLE                    =0x0C72,
    HCI_SET_MWS_PATTERN_CONFIGURATION                   =0x0C73,
    HCI_SET_RESERVED_LT_ADDR                            =0x0C74,
    HCI_DELETE_RESERVED_LT_ADDR                         =0x0C75,
    HCI_SET_CONNECTIONLESS_SLAVE_BROADCAST_DATA         =0x0C76,
    HCI_READ_SYNCHRONIZATION_TRAIN_PARAMETERS           =0x0C77,
    HCI_WRITE_SYNCHRONIZATION_TRAIN_PARAMETERS          =0x0C78,
    HCI_READ_SECURE_CONNECTIONS_HOST_SUPPORT            =0x0C79,
    HCI_WRITE_SECURE_CONNECTIONS_HOST_SUPPORT           =0x0C7A,
    HCI_READ_AUTHENTICATED_PAYLOAD_TIMEOUT              =0x0C7B,
    HCI_WRITE_AUTHENTICATED_PAYLOAD_TIMEOUT             =0x0C7C,
    HCI_READ_LOCAL_OOB_EXTENDED_DATA                    =0x0C7D,
    HCI_READ_EXTENDED_PAGE_TIMEOUT                      =0x0C7E,
    HCI_WRITE_EXTENDED_PAGE_TIMEOUT                     =0x0C7F,
    HCI_READ_EXTENDED_INQUIRY_LENGTH                    =0x0C80,
    HCI_WRITE_EXTENDED_INQUIRY_LENGTH                   =0x0C81

};


//HCI informational commands, ogf is defined as 0x04
enum HCI_INFOMATION_COMMANDS
{
    HCI_READ_LOCAL_VERSION_INFORMATION                  =0x1001,
    HCI_READ_LOCAL_SUPPORTED_COMMANDS                   =0x1002,
    HCI_READ_LOCAL_SUPPORTED_FEATURES                   =0x1003,
    HCI_READ_LOCAL_EXTENDED_FEATURES                    =0x1004,
    HCI_READ_BUFFER_SIZE                                =0x1005,
    HCI_READ_BDADDR                                     =0x1009,
    HCI_READ_DATA_BLOCK_SIZE                            =0x100A,
    HCI_READ_LOCAL_SUPPORTED_CODECS                     =0x100B
};


//HCI status commands, ogf is defined as 0x05
enum HCI_STATUS_COMMANDS
{
    HCI_READ_FAILED_CONTACT_COUNTER	                    =0x1401,
    HCI_RESET_FAILED_CONTACT_COUNTER                    =0x1402,
    HCI_READ_LINK_QUALITY                               =0x1403,
    HCI_READ_RSSI                                       =0x1405,
    HCI_READ_AFH_CHANNEL_MAP                            =0x1406,
    HCI_READ_CLOCK                                      =0x1407,
    HCI_READ_ENCRYPTION_KEY_SIZE                        =0x1408,
    HCI_READ_LOCAL_AMP_INFO                             =0x1409,
    HCI_READ_LOCAL_AMP_ASSOC                            =0x140A,
    HCI_WRITE_REMOTE_AMP_ASSOC                          =0x140B,
    HCI_GET_MWS_TRANSPORT_LAYER_CONFIGURATION           =0x140C,
    HCI_SET_TRIGGERED_CLOCK_CAPTURE                     =0x140D
};


//HCI test commands, ogf is defined 0x06
enum HCI_TEST_COMMANDS
{
    HCI_READ_LOOP_BACK_MODE                             =0x1801,
    HCI_WRITE_LOOP_BACK_MODE                            =0x1802,
    HCI_ENABLE_DUT                                      =0x1803,
    HCI_WRITE_SIMPLE_PAIRING_DEBUG_MODE                 =0x1804,
    HCI_ENABLE_AMP_RECEIVER_REPORTS                     =0x1807,
    HCI_AMP_TEST_END                                    =0x1808,
    HCI_AMP_TEST                                        =0x1809,
    HCI_WRITE_SECURE_CONNECTIONS_TEST_MODE              =0x180A
    
};


//vendor command, ogf is defined as 0x3f
enum HCI_VENDOR_COMMANDS
{
    HCI_READ_MEMORY	                                    = 0xFC01,
    HCI_WRITE_MEMORY                                    = 0xFC02,
    HCI_READ_BLE_REGISTER                               = 0xFC09,
    HCI_WRITE_BLE_REGISTER                              = 0xFC0A,
    HCI_READ_RF_REGISTER                                = 0xFC0D,
    HCI_WRITE_RF_REGISTER							    = 0xFC0E,
    HCI_SYS_CONFIG                                      = 0xFC70,
    HCI_SET_PUBLIC_ADDRESS                              = 0xFC73,
    HCI_READ_EFUSE                                      = 0xFC74,
    HCI_PREVENT_SLEEP                                   = 0xFC75,
    HCI_REMOVE_RSVD_ACTIVITY                            = 0xFC76
};


//HCI LE Controller Commands, ogf is defined as 0x08
enum HCI_LE_CONTROLLER_COMMANDS
{
    HCI_LE_SET_EVENT_MASK                               =0x2001,
    HCI_LE_READ_BUFFER_SIZE                             =0x2002,
    HCI_LE_READ_LOCAL_SUPPORTED_FEATURES                =0x2003,
    HCI_LE_SET_RANDOM_ADDRESS                           =0x2005,
    HCI_LE_SET_ADVERTISING_PARAMETERS                   =0x2006,
    HCI_LE_READ_ADVERTISING_CHANNEL_TXPOWER             =0x2007,
    HCI_LE_SET_ADVERTISING_DATA                         =0x2008,
    HCI_LE_SET_SCAN_RESPONSE_DATA                       =0x2009,
    HCI_LE_SET_ADVERTISE_ENABLE                         =0x200A,
    HCI_LE_SET_SCAN_PARAMETERS                          =0x200B,
    HCI_LE_SET_SCAN_ENABLE                              =0x200C,
    HCI_LE_CREATE_CONNECTION                            =0x200D,
    HCI_LE_CREATE_CONNECTION_CANCEL                     =0x200E,
    HCI_LE_READ_WHITELIST_SIZE                          =0x200F,
    HCI_LE_CLEAR_WHITELIST                              =0x2010,
    HCI_LE_ADD_DEVICE_TO_WHITELIST                      =0x2011,
    HCI_LE_REMOVE_DEVICE_FROM_WHITELIST                 =0x2012,
    HCI_LE_CONNECTION_UPDATE                            =0x2013,
    HCI_LE_SET_HOST_CHANNEL_CLASSIFICATION              =0x2014,
    HCI_LE_READ_CHANNEL_MAP                             =0x2015,
    HCI_LE_READ_REMOTE_USED_FEATURES                    =0x2016,
    HCI_LE_ENCRYPT                                      =0x2017,
    HCI_LE_RAND                                         =0x2018,
    HCI_LE_START_ENCRYPTION                             =0x2019,
    HCI_LE_LONG_TERM_KEY_REQUEST_REPLY                  =0x201A,
    HCI_LE_LONG_TERM_KEY_REQUEST_NEGATIVE_REPLY         =0x201B,
    HCI_LE_READ_SUPPORTED_STATES                        =0x201C,
    HCI_LE_RECEIVER_TEST                                =0x201D,
    HCI_LE_TRANSMITTER_TEST                             =0x201E,
    HCI_LE_TEST_END                                     =0x201F,
    HCI_LE_REMOTE_CONN_PARAM_REQ_REPLY                  =0x2020,
    HCI_LE_REMOTE_CONN_PARAM_REQ_NEGATIVE_REPLY         =0x2021,
    HCI_LE_SET_DATA_LENGTH                              =0x2022,
    HCI_LE_READ_SUGGESTED_DEFAULT_DATA_LENGTH           =0x2023,
    HCI_LE_WRITE_SUGGESTED_DEFAULT_DATA_LENGTH          =0x2024,
    HCI_LE_READ_LOCAL_P256_PUBLICKEY                    =0x2025,
    HCI_LE_GENERATE_DHKEY                               =0x2026,
    HCI_LE_ADD_DEVICE_TO_RESOLVING_LIST                 =0x2027,
    HCI_LE_REMOVE_DEVICE_FROM_RESOLVING_LIST            =0x2028,
    HCI_LE_CLEAR_RESOLVING_LIST                         =0x2029,
    HCI_LE_READ_RESOLVING_LIST_SIZE                     =0x202A,
    HCI_LE_READ_PEER_RESOLVABLE_ADDRESS                 =0x202B,
    HCI_LE_READ_LOCAL_RESOLVABLE_ADDRESS                =0x202C,
    HCI_LE_SET_ADDRESS_RESOLUTION_ENABLE                =0x202D,
    HCI_LE_SET_RESOLVABLE_PRIVATE_ADDRESS_TIMEOUT       =0x202E,
    HCI_LE_READ_MAXIMUM_DATA_LENGTH                     =0x202F,
    HCI_LE_READ_PHY                                     =0x2030,
    HCI_LE_SET_DEFAULT_PHY                              =0x2031,
    HCI_LE_SET_PHY                                      =0x2032,
    HCI_LE_ENHANCED_RECEIVER_TEST                       =0x2033,
    HCI_LE_ENHANCED_TRANSMITTER_TEST                    =0x2034,
    HCI_LE_SET_ADVERTISING_SET_RANDOM_ADDRESS           =0x2035,
    HCI_LE_SET_EXTENDED_ADVERTISING_PARAMETERS          =0x2036,
    HCI_LE_SET_EXTENDED_ADVERTISING_DATA                =0x2037,
    HCI_LE_SET_EXTENDED_SCAN_RESPONSE_DATA              =0x2038,
    HCI_LE_SET_EXTENDED_ADVERTISING_ENABLE              =0x2039,
    HCI_LE_READ_MAXIMUM_ADVERTISING_DATA_LENGTH         =0x203A,
    HCI_LE_READ_NUMBER_OF_SUPPORTED_ADV_SETS            =0x203B,
    HCI_LE_REMOVE_ADVERTISING_SET                       =0x203C,
    HCI_LE_CLEAR_ADVERTISING_SETS                       =0x203D,
    HCI_LE_SET_PERIODIC_ADVERTISING_PARAMETERS          =0x203E,
    HCI_LE_SET_PERIODIC_ADVERTISING_DATA                =0x203F,
    HCI_LE_SET_PERIODIC_ADVERTISING_ENABLE              =0x2040,
    HCI_LE_SET_EXTENDED_SCAN_PARAMETERS                 =0x2041,
    HCI_LE_SET_EXTENDED_SCAN_ENABLE                     =0x2042,
    HCI_LE_EXTENDED_CREATE_CONNECTION                   =0x2043,
    HCI_LE_PERIODIC_ADVERTISING_CREATESYNC              =0x2044,
    HCI_LE_PERIODIC_ADVERTISING_CREATESYNC_CANCEL       =0x2045,
    HCI_LE_PERIODIC_ADVERTISING_TERMINATE_SYNC          =0x2046,
    HCI_LE_ADD_DEVICE_TO_PERIODIC_ADVERTISER_LIST       =0x2047,
    HCI_LE_REMOVE_DEVICE_FROM_PERIODIC_ADVERTISER_LIST  =0x2048,
    HCI_LE_CLEAR_PERIODIC_ADVERTISER_LIST               =0x2049,
    HCI_LE_READ_PERIODIC_ADVERTISER_LIST_SIZE           =0x204A,
    HCI_LE_READ_TRANSMIT_POWER                          =0x204B,
    HCI_LE_READ_RF_PATH_COMPENSATION                    =0x204C,
    HCI_LE_WRITE_RF_PATH_COMPENSATION                   =0x204D,
    HCI_LE_SET_PRIVACY_MODE                             =0x204E,
};


//hci event codes.
enum HCI_EVENT_CODES
{
    HCI_EV_INQUIRY_COMPLETE                             =0x01,
    HCI_EV_INQUIRY_RESULT                               =0x02,
    HCI_EV_CONNECTION_COMPLETE                          =0x03,
    HCI_EV_CONNECTIONR_EQUEST                           =0x04,
    HCI_EV_DISCONNECTION_COMPLETE                       =0x05,
    HCI_EV_AUTHENTICATION_COMPLETE                      =0x06,
    HCI_EV_REMOTE_NAMEREQUEST_COMPLETE                  =0x07,
    HCI_EV_ENCRYPTION_CHANGE                            =0x08,
    HCI_EV_CHANGE_CONNECTION_LINK_KEY_COMPLETE          =0x09,
    HCI_EV_MASTER_LINK_KEY_COMPLETE                     =0x0A,
    HCI_EV_READ_REMOTE_SUPPORTED_FEATURES_COMPLETE      =0x0B,
    HCI_EV_READ_REMOTE_VERSION_INFORMATION_COMPLETE     =0x0C,
    HCI_EV_QOS_SETUP_COMPLETE                           =0x0D,
    HCI_EV_COMMAND_COMPLETE                             =0x0E,
    HCI_EV_COMMAND_STATUS                               =0x0F,
    HCI_EV_HARDWAR_EERROR                               =0x10,
    HCI_EV_FLUSH_OCCURRED                               =0x11,
    HCI_EV_ROLE_CHANGE                                  =0x12,
    HCI_EV_NUM_COMPLETED_PACKETS                        =0x13,
    HCI_EV_MODE_CHANGE                                  =0x14,
    HCI_EV_RETURN_LINK_KEYS                             =0x15,
    HCI_EV_PIN_CODE_REQUEST                             =0x16,
    HCI_EV_LINK_KEY_REQUEST                             =0x17,
    HCI_EV_LINK_KEY_NOTIFICATION                        =0x18,
    HCI_EV_LOOP_BACK_COMMAND                            =0x19,
    HCI_EV_DATA_BUFFER_OVER_FLOW                        =0x1A,
    HCI_EV_MAX_SLOTS_CHANGE                             =0x1B,
    HCI_EV_READ_CLOCK_OFFSET_COMPLETE                   =0x1C,
    HCI_EV_CONNECTION_PACKET_TYPE_CHANGED               =0x1D,
    HCI_EV_QOS_VIOLATION                                =0x1E,
    HCI_EV_PAGE_SCAN_MODE_CHANGE                        =0x1F,
    HCI_EV_PAGE_SCAN_REPETITION_MODE_CHANGE             =0x20,
    HCI_EV_FLOW_SPECIFICATION_COMPLETE                  =0x21,
    HCI_EV_INQUIRY_RESULT_WITH_RSSI                     =0x22,
    HCI_EV_READ_REMOTE_EXTENDED_FEATURES_COMPLETE       =0x23,
    HCI_EV_SYNCHRONOUS_CONNECTION_COMPLETE              =0x2C,
    HCI_EV_SYNCHRONOUS_CONNECTION_CHANGED               =0x2D,
    HCI_EV_SNIFF_SUBRATING                              =0x2E,
    HCI_EV_EXTENDED_INQUIRY_RESULT                      =0x2F,
    HCI_EV_ENCRYPTION_KEY_REFRESH_COMPLETE              =0x30,
    HCI_EV_IO_CAPABILITY_REQUEST                        =0x31,
    HCI_EV_IO_CAPABILITY_RESPONSE                       =0x32,
    HCI_EV_USER_CONFIRMATION_REQUEST                    =0x33,
    HCI_EV_USER_PASSKEY_REQUEST                         =0x34,
    HCI_EV_REMOTE_OOB_DATA_REQUEST                      =0x35,
    HCI_EV_SIMPLE_PAIRING_COMPLETE                      =0x36,
    HCI_EV_LINK_SUPERVISION_TIMEOUT                     =0x38,
    HCI_EV_ENHANCED_FLUSH_COMPLETE                      =0x39,
    HCI_EV_USER_PASSKEY_NOTIFICATION                    =0x3B,
    HCI_EV_KEY_PRESS_NOTIFICATION                       =0x3C,
    HCI_EV_REMOTE_HOST_SUPPORTED_FEATURES_NOTIFICATION  =0x3D,
    HCI_EV_LE_META                                      =0x3E,
    HCI_EV_PHYSICAL_LINK_COMPLETE                       =0x40,
    HCI_EV_CHANNEL_SELECTED                             =0x41,
    HCI_EV_DISCONNECTION_PHYSICAL_LINK_COMPLETE         =0x42,
    HCI_EV_PHYSICAL_LINK_LOSS_EARLY_WARNING             =0x43,
    HCI_EV_PHYSICAL_LINK_RECOVERY                       =0x44,
    HCI_EV_LOGICAL_LINK_COMPLETE                        =0x45,
    HCI_EV_DISCONNECTION_LOGICAL_LINK_COMPLETE          =0x46,
    HCI_EV_FLOW_SPEC_MODIFY_COMPLETE                    =0x47,
    HCI_EV_NUMBER_OF_COMPLETED_DATA_BLOCKS              =0x48,
    HCI_EV_SHORT_RANGE_MODE_CHANGE_COMPLETE             =0x49,
    HCI_EV_AMP_STATUS_CHANGE                            =0x4A,
    HCI_EV_AMP_START_TEST                               =0x4B,
    HCI_EV_AMP_TEST_END                                 =0x4C,
    HCI_EV_AMP_RECEIVE_RREPORT                          =0x4D,
    HCI_EV_TRIGGERED_CLOCK_CAPTURE                      =0x4E,
    HCI_EV_SYNCHRONIZATION_TRAIN_COMPLETE               =0x4F,
    HCI_EV_SYNCHRONIZATION_TRAIN_RECEIVED               =0x50,
    HCI_EV_CONNECTIONLESS_SLAVE_BROADCAST_RECEIVED      =0x51,
    HCI_EV_CONNECTIONLESS_SLAVE_BROADCAST_TIMEOUT       =0x52,
    HCI_EV_TRUNCATED_PAGE_COMPLETE                      =0x53,
    HCI_EV_SLAVE_PAGE_RESPONSE_TIMEOUT                  =0x54,
    HCI_EV_CONLESS_SLAVE_BROADCAST_CHANNEL_MAP_CHANGE   =0x55,
    HCI_EV_INQUIRY_RESPONSE_NOTIFICATION                =0x56,
    HCI_EV_AUTHENTICATED_PAYLOAD_TIMEOUT_EXPIRED        =0x57,
    HCI_EV_SAM_STATUS_CHANGE                            =0x58,
    HCI_EV_RMIC_ROM_INDICATOR							=0xff
};

// hci LE subevent codes
enum HCI_LE_SUBEVENT_CODES
{
    LE_EV_CONNECTION_COMPLETE                           =0x01,
    LE_EV_ADVERTISING_REPORT                            =0x02,
    LE_EV_CONNECTION_UPDATE_COMPLETE                    =0x03,
    LE_EV_READ_REMOTE_USED_FEATURES_COMPLETE            =0x04,
    LE_EV_LONG_TERM_KEY_REQUEST                         =0x05,
    LE_EV_REMOTE_CONNECTION_PARAMETER_REQUEST           =0x06,
    LE_EV_DATA_LENGTH_CHANGE                            =0x07,
    LE_EV_READ_LOCAL_P256_PUBLICKEY_COMPLETE            =0x08,
    LE_EV_GENERATE_DHKEY_COMPLETE                       =0x09,
    LE_EV_ENHANCED_CONNECTION_COMPLETE                  =0x0A,
    LE_EV_DIRECT_ADVERTISING_REPORT                     =0x0B,
    LE_EV_PHY_UPDATE_COMPLETE                           =0x0C,
    LE_EV_EXTENDED_ADVERTISING_REPORT                   =0x0D,
    LE_EV_PERIODIC_ADVERTISING_SYNCESTABLISHED          =0x0E,
    LE_EV_PERIODIC_ADVERTISING_REPORT                   =0x0F,
    LE_EV_PERIODIC_ADVERTISING_SYNC_LOST                =0x10,
    LE_EV_SCAN_TIMEOUT                                  =0x11,
    LE_EV_ADVERTISING_SET_TERMINATED                    =0x12,
    LE_EV_SCAN_REQUEST_RECEIVED                         =0x13,
    LE_EV_CHANNEL_SELECTION_ALGORITHM                   =0x14 
};


//HCI error codes
enum HCI_ERROR_CODES
{
    HCI_NOERROR                                 =0x00,
    HCI_ERR_UNKNOWN_COMMAND                     =0x01,
    HCI_ERR_UNKNOWN_CONNECTION                  =0x02,
    HCI_ERR_HARDWARE_FAILURE                    =0x03,
    HCI_ERR_PAGE_TIMEOUT                        =0x04,
    HCI_ERR_AUTHENTICATION_FAILURE              =0x05,
    HCI_ERR_KEY_MISSING                         =0x06,
    HCI_ERR_MEMORY_CAP_EXCEEDED                 =0x07,
    HCI_ERR_CONNECTION_TIMEOUT                  =0x08,
    HCI_ERR_CONNECTION_LIMITED                  =0x09,
    HCI_ERR_SCO_LIMIT_TO_DEVICE                 =0x0A,
    HCI_ERR_CONNECTION_EXIST                    =0x0B,
    HCI_ERR_COMMAND_DISALLOWED                  =0x0C,
    HCI_ERR_CONNECTION_NO_RESOURCES             =0x0D,
    HCI_ERR_CONNECTION_LOW_SECURITY             =0x0E,
    HCI_ERR_CONNECTION_BAD_ADDR                 =0x0F,
    HCI_ERR_CONNECTION_ACCEPT_TIMEOUT           =0x10,
    HCI_ERR_UNSUPPORTED_FEATURE_PARAM           =0x11,
    HCI_ERR_INVALID_HCI_PARAM                   =0x12,
    HCI_ERR_REMOTE_USER_TEMINATED_CONN          =0x13,
    HCI_ERR_REMOTE_DETACH_NO_RESOURCE           =0x14,
    HCI_ERR_REMOTE_TERMINATED_POWEROFF          =0x15,
    HCI_ERR_CONN_TERMINATED_BY_HOST             =0x16,
    HCI_ERR_REPEATED_ATTEMPTS                   =0x17,
    HCI_ERR_PAIRING_NOT_ALLOWED                 =0x18,
    HCI_ERR_UNKNOWN_LMP_PDU                     =0x19,
    HCI_ERR_UNSUPPORTED_REMOTE_FEATURE          =0x1A,
    HCI_ERR_SCO_OFFSET_REJECTED                 =0x1B,
    HCI_ERR_SCO_INTERVAL_REJECTED               =0x1C,
    HCI_ERR_SCO_AIR_MODE_REJECTED               =0x1D,
    HCI_ERR_INVALID_LMP_PARAM                   =0x1E,
    HCI_ERR_UNSPECIFIED_ERROR                   =0x1F,
    HCI_ERR_UNSUPPORTED_LMP_VALUE               =0x20,
    HCI_ERR_ROLE_CHANGE_NOT_ALLOWED             =0x21,
    HCI_ERR_LMP_RESPONSE_TIMEOUT                =0x22,
    HCI_ERR_LMP_TRANSACTION_COLLISION           =0x23,
    HCI_ERR_LMP_PDU_NOT_ALLOWED                 =0x24,
    HCI_ERR_ENCRYPTION_MODE_NOT_ACCEPT          =0x25,
    HCI_ERR_LINK_KEY_CANNOT_BE_CHANGED          =0x26,
    HCI_ERR_REQUEST_QOS_NOT_SUPPORTED           =0x27,
    HCI_ERR_INSTANT_PASSED                      =0x28,
    HCI_ERR_PAIR_WITH_UK_NOT_SUPPORTED          =0x29,
    HCI_ERR_DIFF_TRANSACTION_COLLISION          =0x2A,
    HCI_ERR_QOS_UNACCEPTABLE_PARAM              =0x2C,
    HCI_ERR_QOS_REJECTED                        =0x2D,
    HCI_ERR_CHN_ASSESSMENT_NOT_SUPPORT          =0x2E,
    HCI_ERR_INSUFFICIENT_SECURITY               =0x2F,
    HCI_ERR_PARAM_OUT_OF_RANGE                  =0x30,
    HCI_ERR_ROLE_SWITCH_PENDING                 =0x32,
    HCI_ERR_RESERVED_SLOT_VIOLATION             =0x34,
    HCI_ERR_ROLE_SWITCH_FAILED                  =0x35,
    HCI_ERR_EIR_TOO_LARGE                       =0x36,
    HCI_ERR_SP_NOT_SUPPORTED_BY_HOST            =0x37,
    HCI_ERR_HOST_BUSY_PAIRING                   =0x38,
    HCI_ERR_NO_SUITABLE_CHANNEL                 =0x39,
    HCI_ERR_CONTROLLER_BUSY                     =0x3A,
    HCI_ERR_UNACCEPTABLE_CONN_PARAM             =0x3B,
    HCI_ERR_ADVERTISING_TIMEOUT                 =0x3C,
    HCI_ERR_CONN_TERMINATED_MIC_FAIL            =0x3D,
    HCI_ERR_CONN_ESTABLISH_FAILED               =0x3E,
    HCI_ERR_MAC_CONNECTION_FAILED               =0x3F,
    HCI_ERR_CLOCK_ADJUSTMENT_REJECTED           =0x40,
    HCI_ERR_TYPE0_SUBMAP_NOT_DEFINED            =0x41,
    HCI_ERR_UNKNOWN_ADVERTISING_ID              =0x42,
    HCI_ERR_LIMIT_REACHED                       =0x43,
    HCI_ERR_OP_CANCELLED_BY_HOST                =0x44

};


#define HCI_CMD_PKT_HDR_LEN	                0x03
#define HCI_ACL_PKT_HDR_LEN	                0x04
#define HCI_EVENT_PKT_HDR_LEN	            0x02


u_int8 hci_read_address(void);

u_int8 hci_read_local_supported_features(void);

u_int8 hci_disconnect(u_int16 link_handle, u_int8 reason);

u_int8 hci_set_event_mask(u_int8 *event_mask);

u_int8 hci_reset(void);

u_int8 hci_read_remote_version_information(u_int16 link_handle);

u_int8 hci_read_local_extended_features(u_int8 page_number);

u_int8 hci_write_authenticated_payload_timeout(u_int16 link_handle, u_int16 timeout);

u_int8 hci_set_event_mask_page2(const u_int8 *masks);

u_int8 hci_le_read_host_supported(void);

u_int8 hci_le_write_host_supported(u_int8 le_support, u_int8 le_simu);

u_int8 hci_le_set_event_mask(const u_int8 *event_mask);

u_int8 hci_le_read_buffer_size(void);

u_int8 hci_le_read_local_supported_features(void);

u_int8 hci_le_set_random_address(bt_addr_t *address);

u_int8 hci_le_set_advertising_parameters(u_int16 intv_min, u_int16 intv_max,u_int8 adv_type, u_int8 own_addr_type, u_int8 peer_addr_type, bt_addr_t *peer_addr, u_int8 adv_chn_map, u_int8 adv_filt);

u_int8 hci_le_read_advertising_channel_tx_power(void);

u_int8 hci_le_set_advertising_data(u_int8 len, u_int8* data);

u_int8 hci_le_set_scan_response_data(u_int8 len, u_int8* data);

u_int8 hci_le_set_advertising_enable(u_int8 enable);

u_int8 hci_le_set_scan_parameters(u_int8 type, u_int16 intv, u_int16 window, u_int8 own_addr_type, u_int8 filter);

u_int8 hci_le_set_scan_enable(u_int8 enable, u_int8 dup_filter);

u_int8 hci_le_create_connection(u_int16 scan_intv, u_int16 scan_win, u_int8 filter, u_int8 peer_addr_type, bt_addr_t *peer_addr, u_int8 own_addr_type, 
									u_int16 ce_intv_min, u_int16 ce_intv_max, u_int16 latency, u_int16 timeout, u_int16 ce_len_min, u_int16 ce_len_max);

u_int8 hci_le_create_connection_cancel(void);

u_int8 hci_le_read_white_list_size(void);

u_int8 hci_le_clear_white_list(void);

u_int8 hci_le_add_device_to_white_list(u_int8 type, bt_addr_t *addr);

u_int8 hci_le_remove_device_from_white_list(u_int8 type, bt_addr_t *addr);

u_int8 hci_le_connection_update(u_int16 link_handle, u_int16 intv_min, u_int16 intv_max, u_int16 latency, u_int16 timeout, u_int16 ce_len_min, u_int16 ce_len_max);

u_int8 hci_le_set_host_channel_classification(u_int8 *chn_map);

u_int8 hci_le_read_channel_map(u_int16 link_handle);

u_int8 hci_le_read_remote_used_features(u_int16 link_handle);

u_int8 hci_le_encrypt(u_int8 *key, u_int8* data);

u_int8 hci_le_rand(void);

u_int8 hci_le_start_encryption(u_int16 link_handle, u_int8 *random_num, u_int16 encry_diver, u_int8 *long_key);

u_int8 hci_le_long_term_key_request_reply(u_int16 link_handle, u_int8 *long_key);

u_int8 hci_le_long_term_key_request_negative_reply(u_int16 link_handle);

u_int8 hci_le_read_supported_states(void);

u_int8 hci_le_receiver_test(u_int8 rx_freq);

u_int8 hci_le_transmitter_test(u_int8 tx_freq, u_int8 data_len, u_int8 payload);

u_int8 hci_le_test_end(void);

u_int8 hci_le_remote_connection_parameter_request_reply(u_int16 link_handle, u_int16 intv_min, u_int16 intv_max,u_int16 latency, u_int16 timeout, u_int16 min_ce_len,u_int16 max_ce_len);

u_int8 hci_le_remote_connection_parameter_request_negative_reply(u_int16 handle, u_int8 reason);

u_int8 hci_le_set_data_length(u_int16 handle,u_int16 tx_octets,u_int16 tx_time);

u_int8 hci_le_read_suggested_default_data_length(void);

u_int8 hci_le_write_suggested_default_data_length(u_int16 max_tx_octets, u_int16 max_tx_time);

u_int8 hci_le_read_maximum_data_length(void);

u_int8 hci_le_read_local_p256_public_key(void);

u_int8 hci_le_generate_dh_key(u_int8* remote_p256);

u_int8 hci_le_add_device_to_resolving_list(u_int8 peer_addr_type, bt_addr_t* peer_addr, u_int8* peer_irk, u_int8* local_irk);

u_int8 hci_le_remove_device_from_resolving_list(u_int8 peer_addr_type, bt_addr_t* peer_addr);

u_int8 hci_le_clear_resolving_list(void);

u_int8 hci_le_read_resolving_list_size(void);

u_int8 hci_le_read_peer_resolvable_address(u_int8 peer_addr_type, bt_addr_t* peer_addr);

u_int8 hci_le_read_local_resolvable_address(u_int8 peer_addr_type, bt_addr_t* peer_addr);

u_int8 hci_le_set_address_resolution_enable(u_int8 enable);

u_int8 hci_le_set_resolvable_private_address_timeout(u_int16 timeout);

u_int8 hci_le_read_phy(u_int16 link_handle);

u_int8 hci_le_set_default_phy(u_int8 all_phys, u_int8 tx_phys, u_int8 rx_phys);

u_int8 hci_le_set_phy(u_int16 link_handle, u_int8 all_phys, u_int8 tx_phys, u_int8 rx_phys, u_int16 phy_options);

u_int8 hci_le_enhanced_receiver_test(u_int8 rx_chn, u_int8 phy, u_int8 mod_index);

u_int8 hci_le_enhanced_transmitter_test(u_int8 tx_chn, u_int8 data_len, u_int8 packet_payload, u_int8 phy);

u_int8 hci_le_set_advertising_set_random_address(u_int8 adv_handle, bt_addr_t* random_addr);

u_int8 hci_le_set_extended_advertising_parameters(u_int8 adv_handle, u_int16 adv_prop, u_int32 intv_min,  u_int32 intv_max, u_int8 prim_ch_map, u_int8 own_addr_type, u_int8 peer_addr_type,
                        bt_addr_t *peer_addr, u_int8 filter_policy, u_int8 tx_power, u_int8 prim_phy, u_int8 sec_max_skip, u_int8 sec_phy, u_int8 adv_sid, u_int8 scan_noti_enable);

u_int8 hci_le_set_extended_advertising_data(u_int8 adv_handle, u_int8 operation, u_int8 frag_pref, u_int8 data_len, u_int8* data);

u_int8 hci_le_set_extended_scan_response_data(u_int8 adv_handle, u_int8 operation, u_int8 frag_pref, u_int8 data_len, u_int8* data);

u_int8 hci_le_set_extended_advertising_enable(u_int8 enable, u_int8 num_sets, u_int8 *adv_handle, u_int16 *duration, u_int8 *max_ext_adv_evt);

u_int8 hci_le_read_maximum_advertising_data_length(void);

u_int8 hci_le_read_number_of_supported_advertising_sets(void);

u_int8 hci_le_remove_advertising_set(u_int8 adv_handle);

u_int8 hci_le_clear_advertising_sets(void);

u_int8 hci_le_set_periodic_advertising_parameters(u_int8 adv_handle, u_int16 intv_min, u_int16 intv_max, u_int16 prop);

u_int8 hci_le_set_periodic_advertising_data(u_int8 adv_handle, u_int8 operation, u_int8 data_len, u_int8* data);

u_int8 hci_le_set_periodic_advertising_enable(u_int8 enable, u_int8 adv_handle);

u_int8 hci_le_set_extended_scan_parameters(u_int8 own_addr_type,  u_int8 filter_policy, u_int8 phys, u_int8 *type, u_int16 *intv, u_int16 *window);

u_int8 hci_le_set_extended_scan_enable(u_int8 enable, u_int8 dup_filter, u_int16 duration, u_int16 period);

u_int8 hci_le_extended_create_connection(u_int8 init_filter, u_int8 own_addr_type, u_int8 peer_addr_type, bt_addr_t *peer_addr, u_int8 init_phys, u_int16 *scan_intv,
                                    u_int16 *scan_win, u_int16 *ce_min, u_int16 *ce_max, u_int16 *latency, u_int16 *timeout, u_int16 *min_ce_len, u_int16 *max_ce_len);

u_int8 hci_le_periodic_advertising_create_sync(u_int8 policy, u_int8 sid, u_int8 addr_type, bt_addr_t *addr, u_int16 skip, u_int16 timeout, u_int8 unused);

u_int8 hci_le_periodic_advertising_create_sync_cancel(void);

u_int8 hci_le_periodic_advertising_terminate_sync( u_int16 sync_handle);

u_int8 hci_le_add_device_to_periodic_advertiserList( u_int8 addr_type, bt_addr_t *addr, u_int8 adv_sid);

u_int8 hci_le_remove_device_from_periodic_advertiser_list( u_int8 addr_type, bt_addr_t *addr, u_int8 adv_sid);

u_int8 hci_le_clear_periodic_advertiser_list(void);

u_int8 hci_le_read_periodic_advertiser_list_size(void);

u_int8 hci_le_read_transmit_power(void);

u_int8 hci_le_read_rf_path_compensation(void);

u_int8 hci_le_write_rf_path_compensation( u_int16 tx_value, u_int16 rx_value);

u_int8 hci_le_set_privacy_mode(u_int8 peer_addr_type, bt_addr_t *peer_addr, u_int8 mode);

u_int8 hci_read_rf_register(u_int16 addr);

u_int8 hci_write_rf_register(u_int16 addr, u_int32 value);

u_int8 hci_write_rf_register_array(u_int8 addr_value_len, u_int8* addr_value);

u_int8 hci_read_ble_register(u_int32 address);

u_int8 hci_write_ble_register(u_int32 address, u_int32 value);

u_int8 hci_read_memory(u_int32 start_addr, u_int8 type, u_int8 length);

u_int8 hci_write_memory(u_int32 start_addr, u_int8 type, u_int8 length, u_int8* data);

u_int8 hci_write_efuse(u_int32 data0, u_int32 data1);

u_int8 hci_read_efuse(u_int16 start_bit, u_int16 length);

u_int8 hci_enable_rf(u_int32 value);

u_int8 hci_set_tx_power_level(u_int8 level);

u_int8 hci_prevent_sleep(u_int8 enable);

u_int8 hci_remove_rsvd_activity(void);

u_int8 hci_jump_to_address(u_int32 addr);

u_int8 hci_set_sleep_settings(u_int8 wakeup_pin, u_int8 wakeup_host_pin, u_int16 wakeup_host_thres);

u_int8 hci_set_public_address(bt_addr_t* addr);

u_int8 hci_le_set_conn_cte_receive_parameters(u_int16 conn_handle, u_int8 enable, u_int8 duration, u_int8 len_pattern, u_int8* ant_ids);

u_int8 hci_le_set_conn_cte_transmit_parameters(u_int16 conn_handle, u_int8 cte_types, u_int8 len_pattern, u_int8 *ant_ids);

u_int8 hci_le_conn_cte_request_enable(u_int16 conn_handle, u_int8 enalbe, u_int16 cte_intv, u_int8 cte_len, u_int8 cte_type);

u_int8 hci_le_conn_cte_rsponse_enable(u_int16 conn_handle, u_int8 enable);

u_int8 hci_le_set_connless_cte_transmit_parameters(u_int8 adv_handle, u_int8 cte_length, u_int8 cte_type, u_int8 cte_count, u_int8 len_pattern, u_int8* ant_ids);

u_int8 hci_le_set_connless_cte_transmit_enable(u_int8 adv_handle, u_int8 enable);


#ifdef __cplusplus
};
#endif


#endif

