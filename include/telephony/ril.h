/*
 * Copyright (C) 2006 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the specific language governing permissions and
 * limitations under the License.
 */

#ifndef ANDROID_RIL_H
#define ANDROID_RIL_H 1

#include <stdlib.h>
#include <stdint.h>
#include <telephony/ril_cdma_sms.h>
#include <telephony/ril_nv_items.h>
#include <telephony/ril_msim.h>

#ifdef MTK_RIL
#include <telephony/mtk_ril.h>
#endif

#ifndef FEATURE_UNIT_TEST
#include <sys/time.h>
#endif /* !FEATURE_UNIT_TEST */

#ifdef __cplusplus
extern "C" {
#endif

#ifndef SIM_COUNT
#if defined(ANDROID_SIM_COUNT_2)
#define SIM_COUNT 2
#elif defined(ANDROID_SIM_COUNT_3)
#define SIM_COUNT 3
#elif defined(ANDROID_SIM_COUNT_4)
#define SIM_COUNT 4
#else
#define SIM_COUNT 1
#endif
#endif

/*
 * RIL version.
 * Value of RIL_VERSION should not be changed in future. Here onwards,
 * when a new change is supposed to be introduced which could involve new
 * schemes added like Wakelocks, data structures added/updated, etc, we would
 * just document RIL version associated with that change below. When OEM updates its
 * RIL with those changes, they would return that new RIL version during RIL_REGISTER.
 * We should make use of the returned version by vendor to identify appropriate scheme
 * or data structure version to use.
 *
 * Documentation of RIL version and associated changes
 * RIL_VERSION = 12 : This version corresponds to updated data structures namely
 *		    RIL_Data_Call_Response_v11, RIL_SIM_IO_v6, RIL_CardStatus_v6,
 *		    RIL_SimRefreshResponse_v7, RIL_CDMA_CallWaiting_v6,
 *		    RIL_LTE_SignalStrength_v8, RIL_SignalStrength_v10, RIL_CellIdentityGsm_v12
 *		    RIL_CellIdentityWcdma_v12, RIL_CellIdentityLte_v12,RIL_CellInfoGsm_v12,
 *		    RIL_CellInfoWcdma_v12, RIL_CellInfoLte_v12, RIL_CellInfo_v12.
 *
 * RIL_VERSION = 13 : This version includes new wakelock semantics and as the first
 *		    strongly versioned version it enforces structure use.
 *
 * RIL_VERSION = 14 : New data structures are added, namely RIL_CarrierMatchType,
 *		    RIL_Carrier, RIL_CarrierRestrictions and RIL_PCO_Data.
 *		    New commands added: RIL_REQUEST_SET_CARRIER_RESTRICTIONS,
 *		    RIL_REQUEST_GET_CARRIER_RESTRICTIONS and RIL_UNSOL_PCO_DATA.
 *
 * RIL_VERSION = 15 : New commands added:
 *		    RIL_UNSOL_MODEM_RESTART,
 *		    RIL_REQUEST_SEND_DEVICE_STATE,
 *		    RIL_REQUEST_SET_UNSOLICITED_RESPONSE_FILTER,
 *		    RIL_REQUEST_SET_SIM_CARD_POWER,
 *		    RIL_REQUEST_SET_CARRIER_INFO_IMSI_ENCRYPTION,
 *		    RIL_UNSOL_CARRIER_INFO_IMSI_ENCRYPTION
 *		    The new parameters for RIL_REQUEST_SETUP_DATA_CALL,
 *		    Updated data structures: RIL_DataProfileInfo_v15, RIL_InitialAttachApn_v15
 *		    New data structure RIL_DataRegistrationStateResponse,
 *		    RIL_VoiceRegistrationStateResponse same is
 *		    used in RIL_REQUEST_DATA_REGISTRATION_STATE and
 *		    RIL_REQUEST_VOICE_REGISTRATION_STATE respectively.
 *		    New data structure RIL_OpenChannelParams.
 *		    RIL_REQUEST_START_NETWORK_SCAN
 *		    RIL_REQUEST_STOP_NETWORK_SCAN
 *		    RIL_UNSOL_NETWORK_SCAN_RESULT
 */
#ifndef RIL_VERSION
#define RIL_VERSION 15
#endif
#define LAST_IMPRECISE_RIL_VERSION 12
#define RIL_VERSION_MIN 6

#define CDMA_ALPHA_INFO_BUFFER_LENGTH 64
#define CDMA_NUMBER_INFO_BUFFER_LENGTH 81

#define MAX_RILDS 3
#define MAX_SERVICE_NAME_LENGTH 6
#define MAX_CLIENT_ID_LENGTH 2
#define MAX_DEBUG_SOCKET_NAME_LENGTH 20
#define MAX_QEMU_PIPE_NAME_LENGTH  11
#define MAX_UUID_LENGTH 64
#define MAX_BANDS 8
#define MAX_CHANNELS 32
#define MAX_RADIO_ACCESS_NETWORKS 8

typedef void * RIL_Token;

typedef enum {
    RIL_SOCKET_1,
#if (SIM_COUNT >= 2)
    RIL_SOCKET_2,
#if (SIM_COUNT >= 3)
    RIL_SOCKET_3,
#endif
#if (SIM_COUNT >= 4)
    RIL_SOCKET_4,
#endif
#endif
    RIL_SOCKET_NUM,
    IMS_RIL_SOCKET_1,
    RIL_SOCKET_NUM_TOTAL
} RIL_SOCKET_ID;

typedef enum {
    RIL_E_SUCCESS = 0,
    RIL_E_RADIO_NOT_AVAILABLE = 1,
    RIL_E_GENERIC_FAILURE = 2,
    RIL_E_PASSWORD_INCORRECT = 3,
    RIL_E_SIM_PIN2 = 4,
    RIL_E_SIM_PUK2 = 5,
    RIL_E_REQUEST_NOT_SUPPORTED = 6,
    RIL_E_CANCELLED = 7,
    RIL_E_OP_NOT_ALLOWED_DURING_VOICE_CALL = 8,
    RIL_E_OP_NOT_ALLOWED_BEFORE_REG_TO_NW = 9,
    RIL_E_SMS_SEND_FAIL_RETRY = 10,
    RIL_E_SIM_ABSENT = 11,
    RIL_E_SUBSCRIPTION_NOT_AVAILABLE = 12,
    RIL_E_MODE_NOT_SUPPORTED = 13,
    RIL_E_FDN_CHECK_FAILURE = 14,
    RIL_E_ILLEGAL_SIM_OR_ME = 15,
    RIL_E_MISSING_RESOURCE = 16,
    RIL_E_NO_SUCH_ELEMENT = 17,
    RIL_E_DIAL_MODIFIED_TO_USSD = 18,
    RIL_E_DIAL_MODIFIED_TO_SS = 19,
    RIL_E_DIAL_MODIFIED_TO_DIAL = 20,
    RIL_E_USSD_MODIFIED_TO_DIAL = 21,
    RIL_E_USSD_MODIFIED_TO_SS = 22,
    RIL_E_USSD_MODIFIED_TO_USSD = 23,
    RIL_E_SS_MODIFIED_TO_DIAL = 24,
    RIL_E_SS_MODIFIED_TO_USSD = 25,
    RIL_E_SUBSCRIPTION_NOT_SUPPORTED = 26,
    RIL_E_SS_MODIFIED_TO_SS = 27,
    RIL_E_LCE_NOT_SUPPORTED = 36,
    RIL_E_NO_MEMORY = 37,
    RIL_E_INTERNAL_ERR = 38,
    RIL_E_SYSTEM_ERR = 39,
    RIL_E_MODEM_ERR = 40,
    RIL_E_INVALID_STATE = 41,
    RIL_E_NO_RESOURCES = 42,
    RIL_E_SIM_ERR = 43,
    RIL_E_INVALID_ARGUMENTS = 44,
    RIL_E_INVALID_SIM_STATE = 45,
    RIL_E_INVALID_MODEM_STATE = 46,
    RIL_E_INVALID_CALL_ID = 47,
    RIL_E_NO_SMS_TO_ACK = 48,
    RIL_E_NETWORK_ERR = 49,
    RIL_E_REQUEST_RATE_LIMITED = 50,
    RIL_E_SIM_BUSY = 51,
    RIL_E_SIM_FULL = 52,
    RIL_E_NETWORK_REJECT = 53,
    RIL_E_OPERATION_NOT_ALLOWED = 54,
    RIL_E_EMPTY_RECORD = 55,
    RIL_E_INVALID_SMS_FORMAT = 56,
    RIL_E_ENCODING_ERR = 57,
    RIL_E_INVALID_SMSC_ADDRESS = 58,
    RIL_E_NO_SUCH_ENTRY = 59,
    RIL_E_NETWORK_NOT_READY = 60,
    RIL_E_NOT_PROVISIONED = 61,
    RIL_E_NO_SUBSCRIPTION = 62,
    RIL_E_NO_NETWORK_FOUND = 63,
    RIL_E_DEVICE_IN_USE = 64,
    RIL_E_ABORTED = 65,
    RIL_E_INVALID_RESPONSE = 66,
    RIL_E_OEM_ERROR_1 = 501,
    RIL_E_OEM_ERROR_2 = 502,
    RIL_E_OEM_ERROR_3 = 503,
    RIL_E_OEM_ERROR_4 = 504,
    RIL_E_OEM_ERROR_5 = 505,
    RIL_E_OEM_ERROR_6 = 506,
    RIL_E_OEM_ERROR_7 = 507,
    RIL_E_OEM_ERROR_8 = 508,
    RIL_E_OEM_ERROR_9 = 509,
    RIL_E_OEM_ERROR_10 = 510,
    RIL_E_OEM_ERROR_11 = 511,
    RIL_E_OEM_ERROR_12 = 512,
    RIL_E_OEM_ERROR_13 = 513,
    RIL_E_OEM_ERROR_14 = 514,
    RIL_E_OEM_ERROR_15 = 515,
    RIL_E_OEM_ERROR_16 = 516,
    RIL_E_OEM_ERROR_17 = 517,
    RIL_E_OEM_ERROR_18 = 518,
    RIL_E_OEM_ERROR_19 = 519,
    RIL_E_OEM_ERROR_20 = 520,
    RIL_E_OEM_ERROR_21 = 521,
    RIL_E_OEM_ERROR_22 = 522,
    RIL_E_OEM_ERROR_23 = 523,
    RIL_E_OEM_ERROR_24 = 524,
    RIL_E_OEM_ERROR_25 = 525,
    /* MTK extensions */
    RIL_E_DIAL_STRING_TOO_LONG = 1001,
    RIL_E_TEXT_STRING_TOO_LONG = 1002,
    RIL_E_SIM_MEM_FULL = 1003,
    RIL_E_CALL_BARRED = 1004,
    RIL_E_EXTERNAL_APP_CAUSE_BEGIN = 2000,
    RIL_E_BT_SAP_UNDEFINED = 2001,
    RIL_E_BT_SAP_NOT_ACCESSIBLE = 2002,
    RIL_E_BT_SAP_CARD_REMOVED = 2003,
    RIL_E_VERIFICATION_FAILED = 3000,
    RIL_E_REBOOT_REQUEST = 3001,
    RIL_E_HOLD_FAILED_CAUSED_BY_TERMINATED = 6000
} RIL_Errno;

typedef enum {
    RIL_CALL_ACTIVE = 0,
    RIL_CALL_HOLDING = 1,
    RIL_CALL_DIALING = 2,
    RIL_CALL_ALERTING = 3,
    RIL_CALL_INCOMING = 4,
    RIL_CALL_WAITING = 5
} RIL_CallState;

typedef enum {
    RADIO_STATE_OFF = 0,
    RADIO_STATE_UNAVAILABLE = 1,
    RADIO_STATE_ON = 10
} RIL_RadioState;

typedef enum {
    RADIO_TECH_UNKNOWN = 0,
    RADIO_TECH_GPRS = 1,
    RADIO_TECH_EDGE = 2,
    RADIO_TECH_UMTS = 3,
    RADIO_TECH_IS95A = 4,
    RADIO_TECH_IS95B = 5,
    RADIO_TECH_1xRTT = 6,
    RADIO_TECH_EVDO_0 = 7,
    RADIO_TECH_EVDO_A = 8,
    RADIO_TECH_HSDPA = 9,
    RADIO_TECH_HSUPA = 10,
    RADIO_TECH_HSPA = 11,
    RADIO_TECH_EVDO_B = 12,
    RADIO_TECH_EHRPD = 13,
    RADIO_TECH_LTE = 14,
    RADIO_TECH_HSPAP = 15,
    RADIO_TECH_GSM = 16,
    RADIO_TECH_TD_SCDMA = 17,
    RADIO_TECH_IWLAN = 18,
    RADIO_TECH_LTE_CA = 19
} RIL_RadioTechnology;

typedef enum {
    RAF_UNKNOWN = (1 << RADIO_TECH_UNKNOWN),
    RAF_GPRS = (1 << RADIO_TECH_GPRS),
    RAF_EDGE = (1 << RADIO_TECH_EDGE),
    RAF_UMTS = (1 << RADIO_TECH_UMTS),
    RAF_IS95A = (1 << RADIO_TECH_IS95A),
    RAF_IS95B = (1 << RADIO_TECH_IS95B),
    RAF_1xRTT = (1 << RADIO_TECH_1xRTT),
    RAF_EVDO_0 = (1 << RADIO_TECH_EVDO_0),
    RAF_EVDO_A = (1 << RADIO_TECH_EVDO_A),
    RAF_HSDPA = (1 << RADIO_TECH_HSDPA),
    RAF_HSUPA = (1 << RADIO_TECH_HSUPA),
    RAF_HSPA = (1 << RADIO_TECH_HSPA),
    RAF_EVDO_B = (1 << RADIO_TECH_EVDO_B),
    RAF_EHRPD = (1 << RADIO_TECH_EHRPD),
    RAF_LTE = (1 << RADIO_TECH_LTE),
    RAF_HSPAP = (1 << RADIO_TECH_HSPAP),
    RAF_GSM = (1 << RADIO_TECH_GSM),
    RAF_TD_SCDMA = (1 << RADIO_TECH_TD_SCDMA),
    RAF_LTE_CA = (1 << RADIO_TECH_LTE_CA)
} RIL_RadioAccessFamily;

typedef enum {
    BAND_MODE_UNSPECIFIED = 0,
    BAND_MODE_EURO = 1,
    BAND_MODE_USA = 2,
    BAND_MODE_JPN = 3,
    BAND_MODE_AUS = 4,
    BAND_MODE_AUS_2 = 5,
    BAND_MODE_CELL_800 = 6,
    BAND_MODE_PCS = 7,
    BAND_MODE_JTACS = 8,
    BAND_MODE_KOREA_PCS = 9,
    BAND_MODE_5_450M = 10,
    BAND_MODE_IMT2000 = 11,
    BAND_MODE_7_700M_2 = 12,
    BAND_MODE_8_1800M = 13,
    BAND_MODE_9_900M = 14,
    BAND_MODE_10_800M_2 = 15,
    BAND_MODE_EURO_PAMR_400M = 16,
    BAND_MODE_AWS = 17,
    BAND_MODE_USA_2500M = 18
} RIL_RadioBandMode;

typedef enum {
    RC_PHASE_CONFIGURED = 0,
    RC_PHASE_START = 1,
    RC_PHASE_APPLY = 2,
    RC_PHASE_UNSOL_RSP = 3,
    RC_PHASE_FINISH = 4
} RadioCapabilityPhase;

typedef enum {
    RC_STATUS_NONE = 0,
    RC_STATUS_SUCCESS = 1,
    RC_STATUS_FAIL = 2
} RadioCapabilityStatus;

typedef enum {
    RIL_URC,
    RIL_CMD_1,
    RIL_CMD_2,
    RIL_CMD_3,
    RIL_CMD_4,
    RIL_ATCI,
    RIL_CHANNEL_OFFSET,
    RIL_URC2 = RIL_CHANNEL_OFFSET,
    RIL_CMD2_1,
    RIL_CMD2_2,
    RIL_CMD2_3,
    RIL_CMD2_4,
    RIL_ATCI2,
    RIL_CHANNEL_SET3_OFFSET,
    RIL_URC3 = RIL_CHANNEL_SET3_OFFSET,
    RIL_CMD3_1,
    RIL_CMD3_2,
    RIL_CMD3_3,
    RIL_CMD3_4,
    RIL_ATCI3,
    RIL_CHANNEL_SET4_OFFSET,
    RIL_URC4 = RIL_CHANNEL_SET4_OFFSET,
    RIL_CMD4_1,
    RIL_CMD4_2,
    RIL_CMD4_3,
    RIL_CMD4_4,
    RIL_ATCI4,
    RIL_SUPPORT_CHANNELS
} RILChannelId;

#define RIL_SUPPORT_PROXYS RIL_SUPPORT_CHANNELS
#define RIL_CMD_PROXY_5 RIL_CMD_4
#define RIL_CMD_PROXY_1 RIL_CMD_3
#define RIL_CMD_PROXY_2 RIL_CMD_2
#define RIL_CMD_PROXY_3 RIL_CMD_1
#define RIL_CMD_PROXY_4 RIL_URC
#define RIL_CMD_PROXY_6 RIL_ATCI

#define RIL_PROXY_OFFSET RIL_CHANNEL_OFFSET
#define RIL_CMD2_PROXY_5 RIL_CMD2_4
#define RIL_CMD2_PROXY_1 RIL_CMD2_3
#define RIL_CMD2_PROXY_2 RIL_CMD2_2
#define RIL_CMD2_PROXY_3 RIL_CMD2_1
#define RIL_CMD2_PROXY_4 RIL_URC2
#define RIL_CMD2_PROXY_6 RIL_ATCI2

#define RIL_PROXY_SET3_OFFSET RIL_CHANNEL_SET3_OFFSET
#define RIL_CMD3_PROXY_5 RIL_CMD3_4
#define RIL_CMD3_PROXY_1 RIL_CMD3_3
#define RIL_CMD3_PROXY_2 RIL_CMD3_2
#define RIL_CMD3_PROXY_3 RIL_CMD3_1
#define RIL_CMD3_PROXY_4 RIL_URC3
#define RIL_CMD3_PROXY_6 RIL_ATCI3

#define RIL_PROXY_SET4_OFFSET RIL_CHANNEL_SET4_OFFSET
#define RIL_CMD4_PROXY_5 RIL_CMD4_4
#define RIL_CMD4_PROXY_1 RIL_CMD4_3
#define RIL_CMD4_PROXY_2 RIL_CMD4_2
#define RIL_CMD4_PROXY_3 RIL_CMD4_1
#define RIL_CMD4_PROXY_4 RIL_URC4
#define RIL_CMD4_PROXY_6 RIL_ATCI4

#define RIL_RADIO_CAPABILITY_VERSION 1
typedef struct {
    int version;
    int session;
    int phase;
    int rat;
    char logicalModemUuid[MAX_UUID_LENGTH];
    int status;
} RIL_RadioCapability;

typedef enum {
    PREF_NET_TYPE_GSM_WCDMA = 0,
    PREF_NET_TYPE_GSM_ONLY = 1,
    PREF_NET_TYPE_WCDMA = 2,
    PREF_NET_TYPE_GSM_WCDMA_AUTO = 3,
    PREF_NET_TYPE_CDMA_EVDO_AUTO = 4,
    PREF_NET_TYPE_CDMA_ONLY = 5,
    PREF_NET_TYPE_EVDO_ONLY = 6,
    PREF_NET_TYPE_GSM_WCDMA_CDMA_EVDO_AUTO = 7,
    PREF_NET_TYPE_LTE_CDMA_EVDO = 8,
    PREF_NET_TYPE_LTE_GSM_WCDMA = 9,
    PREF_NET_TYPE_LTE_CMDA_EVDO_GSM_WCDMA = 10,
    PREF_NET_TYPE_LTE_ONLY = 11,
    PREF_NET_TYPE_LTE_WCDMA = 12
} RIL_PreferredNetworkType;

typedef enum {
    CDMA_SUBSCRIPTION_SOURCE_RUIM_SIM = 0,
    CDMA_SUBSCRIPTION_SOURCE_NV = 1
} RIL_CdmaSubscriptionSource;

typedef enum {
    RIL_UUS_TYPE1_IMPLICIT = 0,
    RIL_UUS_TYPE1_REQUIRED = 1,
    RIL_UUS_TYPE1_NOT_REQUIRED = 2,
    RIL_UUS_TYPE2_REQUIRED = 3,
    RIL_UUS_TYPE2_NOT_REQUIRED = 4,
    RIL_UUS_TYPE3_REQUIRED = 5,
    RIL_UUS_TYPE3_NOT_REQUIRED = 6
} RIL_UUS_Type;

typedef enum {
    RIL_UUS_DCS_USP = 0,
    RIL_UUS_DCS_OSIHLP = 1,
    RIL_UUS_DCS_X244 = 2,
    RIL_UUS_DCS_RMCF = 3,
    RIL_UUS_DCS_IA5c = 4
} RIL_UUS_DCS;

typedef struct {
    RIL_UUS_Type uusType;
    RIL_UUS_DCS uusDcs;
    int uusLength;
    char *uusData;
} RIL_UUS_Info;

typedef struct {
    char isPresent;
    char signalType;
    char alertPitch;
    char signal;
} RIL_CDMA_SignalInfoRecord;

typedef struct {
    RIL_CallState state;
    int index;
    int toa;
    char isMpty;
    char isMT;
    char als;
    char isVoice;
    char isVoicePrivacy;
    char *number;
    int numberPresentation;
    char *name;
    int namePresentation;
    RIL_UUS_Info *uusInfo;
} RIL_Call;

typedef struct {
    int cid;
    int active;
    char *type;
    char *apn;
    char *address;
} RIL_Data_Call_Response_v4;

typedef struct {
    int status;
    int suggestedRetryTime;
    int cid;
    int active;
    char *type;
    char *ifname;
    char *addresses;
    char *dnses;
    char *gateways;
    char *pcscf;
    int concatenateNum;
    RIL_Dedicate_Data_Call_Struct *concatenate;
    RIL_Dedicate_Data_Call_Struct defaultBearer;
} RIL_Data_Call_Response_v6;

typedef struct {
    int status;
    int suggestedRetryTime;
    int cid;
    int active;
    char *type;
    char *ifname;
    char *addresses;
    char *dnses;
    char *gateways;
    char *pcscf;
    int concatenateNum;
    RIL_Dedicate_Data_Call_Struct *concatenate;
    RIL_Dedicate_Data_Call_Struct defaultBearer;
} RIL_Data_Call_Response_v9;

typedef struct {
    int status;
    int suggestedRetryTime;
    int cid;
    int active;
    char *type;
    char *ifname;
    char *addresses;
    char *dnses;
    char *gateways;
    char *pcscf;
    int mtu;
    int concatenateNum;
    RIL_Dedicate_Data_Call_Struct *concatenate;
    RIL_Dedicate_Data_Call_Struct defaultBearer;
    int eran_type;
} RIL_Data_Call_Response_v11;

typedef enum {
    RADIO_TECH_3GPP = 1,
    RADIO_TECH_3GPP2 = 2
} RIL_RadioTechnologyFamily;

typedef struct {
    RIL_RadioTechnologyFamily tech;
    unsigned char retry;
    int messageRef;
    union {
        RIL_CDMA_SMS_Message *cdmaMessage;
        char **gsmMessage;
    } message;
} RIL_IMS_SMS_Message;

typedef struct {
    int messageRef;
    char *ackPDU;
    int errorCode;
} RIL_SMS_Response;

typedef struct {
    int status;
    char *pdu;
    char *smsc;
} RIL_SMS_WriteArgs;

typedef struct {
    char *address;
    int clir;
    RIL_UUS_Info *uusInfo;
} RIL_Dial;

typedef struct {
    int command;
    int fileid;
    char *path;
    int p1;
    int p2;
    int p3;
    char *data;
    char *pin2;
} RIL_SIM_IO_v5;

typedef struct {
    int command;
    int fileid;
    char *path;
    int p1;
    int p2;
    int p3;
    char *data;
    char *pin2;
    char *aidPtr;
} RIL_SIM_IO_v6;

typedef struct {
    int sessionid;
    int cla;
    int instruction;
    int p1;
    int p2;
    int p3;
    char *data;
} RIL_SIM_APDU;

typedef struct {
    int sw1;
    int sw2;
    char *simResponse;
} RIL_SIM_IO_Response;

typedef struct {
    int status;
    int reason;
    int serviceClass;
    int toa;
    char *number;
    int timeSeconds;
} RIL_CallForwardInfo;

typedef struct {
    char *cid;
    int rssi;
} RIL_NeighboringCell;

typedef struct {
    char lce_status;
    unsigned int actual_interval_ms;
} RIL_LceStatusInfo;

typedef struct {
    unsigned int last_hop_capacity_kbps;
    unsigned char confidence_level;
    unsigned char lce_suspended;
} RIL_LceDataInfo;

typedef enum {
    RIL_MATCH_ALL = 0,
    RIL_MATCH_SPN = 1,
    RIL_MATCH_IMSI_PREFIX = 2,
    RIL_MATCH_GID1 = 3,
    RIL_MATCH_GID2 = 4
} RIL_CarrierMatchType;

typedef struct {
    const char *mcc;
    const char *mnc;
    RIL_CarrierMatchType match_type;
    const char *match_data;
} RIL_Carrier;

typedef struct {
    int32_t len_allowed_carriers;
    int32_t len_excluded_carriers;
    RIL_Carrier *allowed_carriers;
    RIL_Carrier *excluded_carriers;
} RIL_CarrierRestrictions;

typedef struct {
    const uint8_t *carrierKey;
    const char *KeyIdentifier;
} RIL_CarrierInfoForImsiEncryption;

typedef enum {
    CALL_FAIL_UNOBTAINABLE_NUMBER = 1,
    CALL_FAIL_NO_ROUTE_TO_DESTINATION = 3,
    CALL_FAIL_CHANNEL_UNACCEPTABLE = 6,
    CALL_FAIL_OPERATOR_DETERMINED_BARRING = 8,
    CALL_FAIL_NORMAL = 16,
    CALL_FAIL_BUSY = 17,
    CALL_FAIL_NO_USER_RESPONDING = 18,
    CALL_FAIL_NO_ANSWER_FROM_USER = 19,
    CALL_FAIL_CALL_REJECTED = 21,
    CALL_FAIL_NUMBER_CHANGED = 22,
    CALL_FAIL_PREEMPTION = 25,
    CALL_FAIL_DESTINATION_OUT_OF_ORDER = 27,
    CALL_FAIL_INVALID_NUMBER_FORMAT = 28,
    CALL_FAIL_FACILITY_REJECTED = 29,
    CALL_FAIL_RESP_TO_STATUS_ENQUIRY = 30,
    CALL_FAIL_NORMAL_UNSPECIFIED = 31,
    CALL_FAIL_CONGESTION = 34,
    CALL_FAIL_NETWORK_OUT_OF_ORDER = 38,
    CALL_FAIL_TEMPORARY_FAILURE = 41,
    CALL_FAIL_SWITCHING_EQUIPMENT_CONGESTION = 42,
    CALL_FAIL_ACCESS_INFORMATION_DISCARDED = 43,
    CALL_FAIL_REQUESTED_CIRCUIT_OR_CHANNEL_NOT_AVAILABLE = 44,
    CALL_FAIL_RESOURCES_UNAVAILABLE_OR_UNSPECIFIED = 47,
    CALL_FAIL_QOS_UNAVAILABLE = 49,
    CALL_FAIL_REQUESTED_FACILITY_NOT_SUBSCRIBED = 50,
    CALL_FAIL_INCOMING_CALLS_BARRED_WITHIN_CUG = 55,
    CALL_FAIL_BEARER_CAPABILITY_NOT_AUTHORIZED = 57,
    CALL_FAIL_BEARER_CAPABILITY_UNAVAILABLE = 58,
    CALL_FAIL_SERVICE_OPTION_NOT_AVAILABLE = 63,
    CALL_FAIL_BEARER_SERVICE_NOT_IMPLEMENTED = 65,
    CALL_FAIL_ACM_LIMIT_EXCEEDED = 68,
    CALL_FAIL_REQUESTED_FACILITY_NOT_IMPLEMENTED = 69,
    CALL_FAIL_ONLY_DIGITAL_INFORMATION_BEARER_AVAILABLE = 70,
    CALL_FAIL_SERVICE_OR_OPTION_NOT_IMPLEMENTED = 79,
    CALL_FAIL_INVALID_TRANSACTION_IDENTIFIER = 81,
    CALL_FAIL_USER_NOT_MEMBER_OF_CUG = 87,
    CALL_FAIL_INCOMPATIBLE_DESTINATION = 88,
    CALL_FAIL_INVALID_TRANSIT_NW_SELECTION = 91,
    CALL_FAIL_SEMANTICALLY_INCORRECT_MESSAGE = 95,
    CALL_FAIL_INVALID_MANDATORY_INFORMATION = 96,
    CALL_FAIL_MESSAGE_TYPE_NON_IMPLEMENTED = 97,
    CALL_FAIL_MESSAGE_TYPE_NOT_COMPATIBLE_WITH_PROTOCOL_STATE = 98,
    CALL_FAIL_INFORMATION_ELEMENT_NON_EXISTENT = 99,
    CALL_FAIL_CONDITIONAL_IE_ERROR = 100,
    CALL_FAIL_MESSAGE_NOT_COMPATIBLE_WITH_PROTOCOL_STATE = 101,
    CALL_FAIL_RECOVERY_ON_TIMER_EXPIRED = 102,
    CALL_FAIL_PROTOCOL_ERROR_UNSPECIFIED = 111,
    CALL_FAIL_INTERWORKING_UNSPECIFIED = 127,
    CALL_FAIL_CALL_BARRED = 240,
    CALL_FAIL_FDN_BLOCKED = 241,
    CALL_FAIL_IMSI_UNKNOWN_IN_VLR = 242,
    CALL_FAIL_IMEI_NOT_ACCEPTED = 243,
    CALL_FAIL_DIAL_MODIFIED_TO_USSD = 244,
    CALL_FAIL_DIAL_MODIFIED_TO_SS = 245,
    CALL_FAIL_DIAL_MODIFIED_TO_DIAL = 246,
    CALL_FAIL_RADIO_OFF = 247,
    CALL_FAIL_OUT_OF_SERVICE = 248,
    CALL_FAIL_NO_VALID_SIM = 249,
    CALL_FAIL_RADIO_INTERNAL_ERROR = 250,
    CALL_FAIL_NETWORK_RESP_TIMEOUT = 251,
    CALL_FAIL_NETWORK_REJECT = 252,
    CALL_FAIL_RADIO_ACCESS_FAILURE = 253,
    CALL_FAIL_RADIO_LINK_FAILURE = 254,
    CALL_FAIL_RADIO_LINK_LOST = 255,
    CALL_FAIL_RADIO_UPLINK_FAILURE = 256,
    CALL_FAIL_RADIO_SETUP_FAILURE = 257,
    CALL_FAIL_RADIO_RELEASE_NORMAL = 258,
    CALL_FAIL_RADIO_RELEASE_ABNORMAL = 259,
    CALL_FAIL_ACCESS_CLASS_BLOCKED = 260,
    CALL_FAIL_NETWORK_DETACH = 261,
    CALL_FAIL_CDMA_LOCKED_UNTIL_POWER_CYCLE = 1000,
    CALL_FAIL_CDMA_DROP = 1001,
    CALL_FAIL_CDMA_INTERCEPT = 1002,
    CALL_FAIL_CDMA_REORDER = 1003,
    CALL_FAIL_CDMA_SO_REJECT = 1004,
    CALL_FAIL_CDMA_RETRY_ORDER = 1005,
    CALL_FAIL_CDMA_ACCESS_FAILURE = 1006,
    CALL_FAIL_CDMA_PREEMPTED = 1007,
    CALL_FAIL_CDMA_NOT_EMERGENCY = 1008,
    CALL_FAIL_CDMA_ACCESS_BLOCKED = 1009,
    CALL_FAIL_OEM_CAUSE_1 = 0xf001,
    CALL_FAIL_OEM_CAUSE_2 = 0xf002,
    CALL_FAIL_OEM_CAUSE_3 = 0xf003,
    CALL_FAIL_OEM_CAUSE_4 = 0xf004,
    CALL_FAIL_OEM_CAUSE_5 = 0xf005,
    CALL_FAIL_OEM_CAUSE_6 = 0xf006,
    CALL_FAIL_OEM_CAUSE_7 = 0xf007,
    CALL_FAIL_OEM_CAUSE_8 = 0xf008,
    CALL_FAIL_OEM_CAUSE_9 = 0xf009,
    CALL_FAIL_OEM_CAUSE_10 = 0xf00a,
    CALL_FAIL_OEM_CAUSE_11 = 0xf00b,
    CALL_FAIL_OEM_CAUSE_12 = 0xf00c,
    CALL_FAIL_OEM_CAUSE_13 = 0xf00d,
    CALL_FAIL_OEM_CAUSE_14 = 0xf00e,
    CALL_FAIL_OEM_CAUSE_15 = 0xf00f,
    CALL_FAIL_ERROR_UNSPECIFIED = 0xffff
} RIL_LastCallFailCause;

typedef struct {
    RIL_LastCallFailCause cause_code;
    char *vendor_cause;
} RIL_LastCallFailCauseInfo;

typedef enum {
    PDP_FAIL_NONE = 0,
    PDP_FAIL_OPERATOR_BARRED = 0x08,
    PDP_FAIL_NAS_SIGNALLING = 0x0E,
    PDP_FAIL_LLC_SNDCP = 0x19,
    PDP_FAIL_INSUFFICIENT_RESOURCES = 0x1A,
    PDP_FAIL_MISSING_UKNOWN_APN = 0x1B,
    PDP_FAIL_UNKNOWN_PDP_ADDRESS_TYPE = 0x1C,
    PDP_FAIL_USER_AUTHENTICATION = 0x1D,
    PDP_FAIL_ACTIVATION_REJECT_GGSN = 0x1E,
    PDP_FAIL_ACTIVATION_REJECT_UNSPECIFIED = 0x1F,
    PDP_FAIL_SERVICE_OPTION_NOT_SUPPORTED = 0x20,
    PDP_FAIL_SERVICE_OPTION_NOT_SUBSCRIBED = 0x21,
    PDP_FAIL_SERVICE_OPTION_OUT_OF_ORDER = 0x22,
    PDP_FAIL_NSAPI_IN_USE = 0x23,
    PDP_FAIL_REGULAR_DEACTIVATION = 0x24,
    PDP_FAIL_QOS_NOT_ACCEPTED = 0x25,
    PDP_FAIL_NETWORK_FAILURE = 0x26,
    PDP_FAIL_UMTS_REACTIVATION_REQ = 0x27,
    PDP_FAIL_FEATURE_NOT_SUPP = 0x28,
    PDP_FAIL_TFT_SEMANTIC_ERROR = 0x29,
    PDP_FAIL_TFT_SYTAX_ERROR = 0x2A,
    PDP_FAIL_UNKNOWN_PDP_CONTEXT = 0x2B,
    PDP_FAIL_FILTER_SEMANTIC_ERROR = 0x2C,
    PDP_FAIL_FILTER_SYTAX_ERROR = 0x2D,
    PDP_FAIL_PDP_WITHOUT_ACTIVE_TFT = 0x2E,
    PDP_FAIL_ONLY_IPV4_ALLOWED = 0x32,
    PDP_FAIL_ONLY_IPV6_ALLOWED = 0x33,
    PDP_FAIL_ONLY_SINGLE_BEARER_ALLOWED = 0x34,
    PDP_FAIL_ESM_INFO_NOT_RECEIVED = 0x35,
    PDP_FAIL_PDN_CONN_DOES_NOT_EXIST = 0x36,
    PDP_FAIL_MULTI_CONN_TO_SAME_PDN_NOT_ALLOWED = 0x37,
    PDP_FAIL_MAX_ACTIVE_PDP_CONTEXT_REACHED = 0x41,
    PDP_FAIL_UNSUPPORTED_APN_IN_CURRENT_PLMN = 0x42,
    PDP_FAIL_INVALID_TRANSACTION_ID = 0x51,
    PDP_FAIL_MESSAGE_INCORRECT_SEMANTIC = 0x5F,
    PDP_FAIL_INVALID_MANDATORY_INFO = 0x60,
    PDP_FAIL_MESSAGE_TYPE_UNSUPPORTED = 0x61,
    PDP_FAIL_MSG_TYPE_NONCOMPATIBLE_STATE = 0x62,
    PDP_FAIL_UNKNOWN_INFO_ELEMENT = 0x63,
    PDP_FAIL_CONDITIONAL_IE_ERROR = 0x64,
    PDP_FAIL_MSG_AND_PROTOCOL_STATE_UNCOMPATIBLE = 0x65,
    PDP_FAIL_PROTOCOL_ERRORS = 0x6F,
    PDP_FAIL_APN_TYPE_CONFLICT = 0x70,
    PDP_FAIL_INVALID_PCSCF_ADDR = 0x71,
    PDP_FAIL_INTERNAL_CALL_PREEMPT_BY_HIGH_PRIO_APN = 0x72,
    PDP_FAIL_EMM_ACCESS_BARRED = 0x73,
    PDP_FAIL_EMERGENCY_IFACE_ONLY = 0x74,
    PDP_FAIL_IFACE_MISMATCH = 0x75,
    PDP_FAIL_COMPANION_IFACE_IN_USE = 0x76,
    PDP_FAIL_IP_ADDRESS_MISMATCH = 0x77,
    PDP_FAIL_IFACE_AND_POL_FAMILY_MISMATCH = 0x78,
    PDP_FAIL_EMM_ACCESS_BARRED_INFINITE_RETRY = 0x79,
    PDP_FAIL_AUTH_FAILURE_ON_EMERGENCY_CALL = 0x7A,
    PDP_FAIL_OEM_DCFAILCAUSE_1 = 0x1001,
    PDP_FAIL_OEM_DCFAILCAUSE_2 = 0x1002,
    PDP_FAIL_OEM_DCFAILCAUSE_3 = 0x1003,
    PDP_FAIL_OEM_DCFAILCAUSE_4 = 0x1004,
    PDP_FAIL_OEM_DCFAILCAUSE_5 = 0x1005,
    PDP_FAIL_OEM_DCFAILCAUSE_6 = 0x1006,
    PDP_FAIL_OEM_DCFAILCAUSE_7 = 0x1007,
    PDP_FAIL_OEM_DCFAILCAUSE_8 = 0x1008,
    PDP_FAIL_OEM_DCFAILCAUSE_9 = 0x1009,
    PDP_FAIL_OEM_DCFAILCAUSE_10 = 0x100A,
    PDP_FAIL_OEM_DCFAILCAUSE_11 = 0x100B,
    PDP_FAIL_OEM_DCFAILCAUSE_12 = 0x100C,
    PDP_FAIL_OEM_DCFAILCAUSE_13 = 0x100D,
    PDP_FAIL_OEM_DCFAILCAUSE_14 = 0x100E,
    PDP_FAIL_OEM_DCFAILCAUSE_15 = 0x100F,
    PDP_FAIL_VOICE_REGISTRATION_FAIL = -1,
    PDP_FAIL_DATA_REGISTRATION_FAIL = -2,
    PDP_FAIL_SIGNAL_LOST = -3,
    PDP_FAIL_PREF_RADIO_TECH_CHANGED = -4,
    PDP_FAIL_RADIO_POWER_OFF = -5,
    PDP_FAIL_TETHERED_CALL_ACTIVE = -6,
    PDP_FAIL_ERROR_UNSPECIFIED = 0xffff
} RIL_DataCallFailCause;

typedef enum {
    RIL_DATA_PROFILE_DEFAULT = 0,
    RIL_DATA_PROFILE_TETHERED = 1,
    RIL_DATA_PROFILE_IMS = 2,
    RIL_DATA_PROFILE_FOTA = 3,
    RIL_DATA_PROFILE_CBS = 4,
    RIL_DATA_PROFILE_OEM_BASE = 1000,
    RIL_DATA_PROFILE_INVALID = 0xFFFFFFFF
} RIL_DataProfile;

typedef struct {
    int notificationType;
    int code;
    int index;
    int type;
    char *number;
} RIL_SuppSvcNotification;

#define RIL_CARD_MAX_APPS 8

typedef enum {
    RIL_CARDSTATE_ABSENT = 0,
    RIL_CARDSTATE_PRESENT = 1,
    RIL_CARDSTATE_ERROR = 2,
    RIL_CARDSTATE_RESTRICTED = 3
} RIL_CardState;

typedef enum {
    RIL_PERSOSUBSTATE_UNKNOWN = 0,
    RIL_PERSOSUBSTATE_IN_PROGRESS = 1,
    RIL_PERSOSUBSTATE_READY = 2,
    RIL_PERSOSUBSTATE_SIM_NETWORK = 3,
    RIL_PERSOSUBSTATE_SIM_NETWORK_SUBSET = 4,
    RIL_PERSOSUBSTATE_SIM_CORPORATE = 5,
    RIL_PERSOSUBSTATE_SIM_SERVICE_PROVIDER = 6,
    RIL_PERSOSUBSTATE_SIM_SIM = 7,
    RIL_PERSOSUBSTATE_SIM_NETWORK_PUK = 8,
    RIL_PERSOSUBSTATE_SIM_NETWORK_SUBSET_PUK = 9,
    RIL_PERSOSUBSTATE_SIM_CORPORATE_PUK = 10,
    RIL_PERSOSUBSTATE_SIM_SERVICE_PROVIDER_PUK = 11,
    RIL_PERSOSUBSTATE_SIM_SIM_PUK = 12,
    RIL_PERSOSUBSTATE_RUIM_NETWORK1 = 13,
    RIL_PERSOSUBSTATE_RUIM_NETWORK2 = 14,
    RIL_PERSOSUBSTATE_RUIM_HRPD = 15,
    RIL_PERSOSUBSTATE_RUIM_CORPORATE = 16,
    RIL_PERSOSUBSTATE_RUIM_SERVICE_PROVIDER = 17,
    RIL_PERSOSUBSTATE_RUIM_RUIM = 18,
    RIL_PERSOSUBSTATE_RUIM_NETWORK1_PUK = 19,
    RIL_PERSOSUBSTATE_RUIM_NETWORK2_PUK = 20,
    RIL_PERSOSUBSTATE_RUIM_HRPD_PUK = 21,
    RIL_PERSOSUBSTATE_RUIM_CORPORATE_PUK = 22,
    RIL_PERSOSUBSTATE_RUIM_SERVICE_PROVIDER_PUK = 23,
    RIL_PERSOSUBSTATE_RUIM_RUIM_PUK = 24
} RIL_PersoSubstate;

typedef enum {
    RIL_APPSTATE_UNKNOWN = 0,
    RIL_APPSTATE_DETECTED = 1,
    RIL_APPSTATE_PIN = 2,
    RIL_APPSTATE_PUK = 3,
    RIL_APPSTATE_SUBSCRIPTION_PERSO = 4,
    RIL_APPSTATE_READY = 5
} RIL_AppState;

typedef enum {
    RIL_PINSTATE_UNKNOWN = 0,
    RIL_PINSTATE_ENABLED_NOT_VERIFIED = 1,
    RIL_PINSTATE_ENABLED_VERIFIED = 2,
    RIL_PINSTATE_DISABLED = 3,
    RIL_PINSTATE_ENABLED_BLOCKED = 4,
    RIL_PINSTATE_ENABLED_PERM_BLOCKED = 5
} RIL_PinState;

typedef enum {
    RIL_APPTYPE_UNKNOWN = 0,
    RIL_APPTYPE_SIM = 1,
    RIL_APPTYPE_USIM = 2,
    RIL_APPTYPE_RUIM = 3,
    RIL_APPTYPE_CSIM = 4,
    RIL_APPTYPE_ISIM = 5
} RIL_AppType;

typedef enum {
    RIL_NOT_REG_AND_NOT_SEARCHING = 0,
    RIL_REG_HOME = 1,
    RIL_NOT_REG_AND_SEARCHING = 2,
    RIL_REG_DENIED = 3,
    RIL_UNKNOWN = 4,
    RIL_REG_ROAMING = 5,
    RIL_NOT_REG_AND_EMERGENCY_AVAILABLE_AND_NOT_SEARCHING = 10,
    RIL_NOT_REG_AND_EMERGENCY_AVAILABLE_AND_SEARCHING = 12,
    RIL_REG_DENIED_AND_EMERGENCY_AVAILABLE = 13,
    RIL_UNKNOWN_AND_EMERGENCY_AVAILABLE = 14
} RIL_RegState;

typedef struct {
    RIL_AppType app_type;
    RIL_AppState app_state;
    RIL_PersoSubstate perso_substate;
    char *aid_ptr;
    char *app_label_ptr;
    int pin1_replaced;
    RIL_PinState pin1;
    RIL_PinState pin2;
} RIL_AppStatus;

typedef struct {
    RIL_CardState card_state;
    RIL_PinState universal_pin_state;
    int gsm_umts_subscription_app_index;
    int cdma_subscription_app_index;
    int num_applications;
    RIL_AppStatus applications[RIL_CARD_MAX_APPS];
} RIL_CardStatus_v5;

typedef struct {
    RIL_CardState card_state;
    RIL_PinState universal_pin_state;
    int gsm_umts_subscription_app_index;
    int cdma_subscription_app_index;
    int ims_subscription_app_index;
    int num_applications;
    RIL_AppStatus applications[RIL_CARD_MAX_APPS];
} RIL_CardStatus_v6;

typedef struct {
    int sessionId;
    int command;
    int fileId;
    char *path;
    int p1;
    int p2;
    int p3;
    char *data;
    char *pin2;
    char *aidPtr;
} RIL_UICC_IO_v6;

typedef struct {
    int session_id;
    char *context1;
    char *context2;
} RIL_UICC_Authentication;

typedef struct {
    char *res;
    char *ck;
    char *ik;
    char *kc;
    char *auts;
} RIL_UICC_AkaAuthenticateResponse;

typedef struct {
    char *res;
    char *auts;
} RIL_UICC_GbaAuthenticateBootstrapResponse;

typedef enum {
    SIM_FILE_UPDATE = 0,
    SIM_INIT = 1,
    SIM_RESET = 2,
    APP_INIT = 3,
    SIM_INIT_FULL_FILE_CHANGE = 4,
    SIM_INIT_FILE_CHANGE = 5,
    SESSION_RESET = 6
} RIL_SimRefreshResult;

typedef struct {
    int session_id;
    RIL_SimRefreshResult app_status;
    int *file_id;
} RIL_UICC_ApplicationRefresh;

typedef struct {
    RIL_SimRefreshResult result;
    int ef_id;
    char *aid;
} RIL_SimRefreshResponse_v7;

typedef struct {
    char *number;
    int numberPresentation;
    char *name;
    RIL_CDMA_SignalInfoRecord signalInfoRecord;
} RIL_CDMA_CallWaiting_v5;

typedef struct {
    char *number;
    int numberPresentation;
    char *name;
    RIL_CDMA_SignalInfoRecord signalInfoRecord;
    int number_type;
    int number_plan;
} RIL_CDMA_CallWaiting_v6;

typedef struct {
    int fromServiceId;
    int toServiceId;
    int fromCodeScheme;
    int toCodeScheme;
    unsigned char selected;
} RIL_GSM_BroadcastSmsConfigInfo;

#define RIL_RESTRICTED_STATE_NONE 0x00
#define RIL_RESTRICTED_STATE_CS_EMERGENCY 0x01
#define RIL_RESTRICTED_STATE_CS_NORMAL 0x02
#define RIL_RESTRICTED_STATE_CS_ALL 0x04
#define RIL_RESTRICTED_STATE_PS_ALL 0x10

typedef enum {
    CDMA_OTA_PROVISION_STATUS_SPL_UNLOCKED,
    CDMA_OTA_PROVISION_STATUS_SPC_RETRIES_EXCEEDED,
    CDMA_OTA_PROVISION_STATUS_A_KEY_EXCHANGED,
    CDMA_OTA_PROVISION_STATUS_SSD_UPDATED,
    CDMA_OTA_PROVISION_STATUS_NAM_DOWNLOADED,
    CDMA_OTA_PROVISION_STATUS_MDN_DOWNLOADED,
    CDMA_OTA_PROVISION_STATUS_IMSI_DOWNLOADED,
    CDMA_OTA_PROVISION_STATUS_PRL_DOWNLOADED,
    CDMA_OTA_PROVISION_STATUS_COMMITTED,
    CDMA_OTA_PROVISION_STATUS_OTAPA_STARTED,
    CDMA_OTA_PROVISION_STATUS_OTAPA_STOPPED,
    CDMA_OTA_PROVISION_STATUS_OTAPA_ABORTED
} RIL_CDMA_OTA_ProvisionStatus;

typedef struct {
    int signalStrength;
    int bitErrorRate;
} RIL_GW_SignalStrength;

typedef struct {
    int signalStrength;
    int bitErrorRate;
    int timingAdvance;
} RIL_GSM_SignalStrength_v12;

typedef struct {
    int signalStrength;
    int bitErrorRate;
} RIL_SignalStrengthWcdma;

typedef struct {
    int dbm;
    int ecio;
} RIL_CDMA_SignalStrength;

typedef struct {
    int dbm;
    int ecio;
    int signalNoiseRatio;
} RIL_EVDO_SignalStrength;

typedef struct {
    int signalStrength;
    int rsrp;
    int rsrq;
    int rssnr;
    int cqi;
} RIL_LTE_SignalStrength;

typedef struct {
    int signalStrength;
    int rsrp;
    int rsrq;
    int rssnr;
    int cqi;
    int timingAdvance;
} RIL_LTE_SignalStrength_v8;

typedef struct {
    int rscp;
} RIL_TD_SCDMA_SignalStrength;

typedef struct {
    int isGsm;
    int rssiQdbm;
    int rscpQdbm;
    int Ecn0Qdbm;
} RIL_WCDMA_SignalStrength;

typedef struct {
    RIL_GW_SignalStrength GW_SignalStrength;
    RIL_CDMA_SignalStrength CDMA_SignalStrength;
    RIL_EVDO_SignalStrength EVDO_SignalStrength;
} RIL_SignalStrength_v5;

typedef struct {
    RIL_GW_SignalStrength GW_SignalStrength;
    RIL_CDMA_SignalStrength CDMA_SignalStrength;
    RIL_EVDO_SignalStrength EVDO_SignalStrength;
    RIL_LTE_SignalStrength LTE_SignalStrength;
    RIL_WCDMA_SignalStrength WCDMA_SignalStrength;
} RIL_SignalStrength_v6;

typedef struct {
    RIL_GW_SignalStrength GW_SignalStrength;
    RIL_CDMA_SignalStrength CDMA_SignalStrength;
    RIL_EVDO_SignalStrength EVDO_SignalStrength;
    RIL_LTE_SignalStrength_v8 LTE_SignalStrength;
} RIL_SignalStrength_v8;

typedef struct {
    RIL_GW_SignalStrength GW_SignalStrength;
    RIL_CDMA_SignalStrength CDMA_SignalStrength;
    RIL_EVDO_SignalStrength EVDO_SignalStrength;
    RIL_LTE_SignalStrength_v8 LTE_SignalStrength;
    RIL_TD_SCDMA_SignalStrength TD_SCDMA_SignalStrength;
} RIL_SignalStrength_v10;

typedef struct {
    int mcc;
    int mnc;
    int lac;
    int cid;
} RIL_CellIdentityGsm;

typedef struct {
    int mcc;
    int mnc;
    int lac;
    int cid;
    int arfcn;
    uint8_t bsic;
} RIL_CellIdentityGsm_v12;

typedef struct {
    int mcc;
    int mnc;
    int lac;
    int cid;
    int psc;
} RIL_CellIdentityWcdma;

typedef struct {
    int mcc;
    int mnc;
    int lac;
    int cid;
    int psc;
    int uarfcn;
} RIL_CellIdentityWcdma_v12;

typedef struct {
    int networkId;
    int systemId;
    int basestationId;
    int longitude;
    int latitude;
} RIL_CellIdentityCdma;

typedef struct {
    int mcc;
    int mnc;
    int ci;
    int pci;
    int tac;
} RIL_CellIdentityLte;

typedef struct {
    int mcc;
    int mnc;
    int ci;
    int pci;
    int tac;
    int earfcn;
} RIL_CellIdentityLte_v12;

typedef struct {
    int mcc;
    int mnc;
    int lac;
    int cid;
    int cpid;
} RIL_CellIdentityTdscdma;

typedef struct {
    RIL_CellIdentityGsm cellIdentityGsm;
    RIL_GW_SignalStrength signalStrengthGsm;
} RIL_CellInfoGsm;

typedef struct {
    RIL_CellIdentityGsm_v12 cellIdentityGsm;
    RIL_GSM_SignalStrength_v12 signalStrengthGsm;
} RIL_CellInfoGsm_v12;

typedef struct {
    RIL_CellIdentityWcdma cellIdentityWcdma;
    RIL_SignalStrengthWcdma signalStrengthWcdma;
} RIL_CellInfoWcdma;

typedef struct {
    RIL_CellIdentityWcdma_v12 cellIdentityWcdma;
    RIL_SignalStrengthWcdma signalStrengthWcdma;
} RIL_CellInfoWcdma_v12;

typedef struct {
    RIL_CellIdentityCdma cellIdentityCdma;
    RIL_CDMA_SignalStrength signalStrengthCdma;
    RIL_EVDO_SignalStrength signalStrengthEvdo;
} RIL_CellInfoCdma;

typedef struct {
    RIL_CellIdentityLte cellIdentityLte;
    RIL_LTE_SignalStrength_v8 signalStrengthLte;
} RIL_CellInfoLte;

typedef struct {
    RIL_CellIdentityLte_v12 cellIdentityLte;
    RIL_LTE_SignalStrength_v8 signalStrengthLte;
} RIL_CellInfoLte_v12;

typedef struct {
    RIL_CellIdentityTdscdma cellIdentityTdscdma;
    RIL_TD_SCDMA_SignalStrength signalStrengthTdscdma;
} RIL_CellInfoTdscdma;

typedef enum {
    RIL_CELL_INFO_TYPE_NONE = 0,
    RIL_CELL_INFO_TYPE_GSM = 1,
    RIL_CELL_INFO_TYPE_CDMA = 2,
    RIL_CELL_INFO_TYPE_LTE = 3,
    RIL_CELL_INFO_TYPE_WCDMA = 4,
    RIL_CELL_INFO_TYPE_TD_SCDMA = 5
} RIL_CellInfoType;

typedef enum {
    RIL_TIMESTAMP_TYPE_UNKNOWN = 0,
    RIL_TIMESTAMP_TYPE_ANTENNA = 1,
    RIL_TIMESTAMP_TYPE_MODEM = 2,
    RIL_TIMESTAMP_TYPE_OEM_RIL = 3,
    RIL_TIMESTAMP_TYPE_JAVA_RIL = 4
} RIL_TimeStampType;

typedef struct {
    RIL_CellInfoType cellInfoType;
    int registered;
    RIL_TimeStampType timeStampType;
    uint64_t timeStamp;
    union {
        RIL_CellInfoGsm gsm;
        RIL_CellInfoCdma cdma;
        RIL_CellInfoLte lte;
        RIL_CellInfoWcdma wcdma;
        RIL_CellInfoTdscdma tdscdma;
    } CellInfo;
} RIL_CellInfo;

typedef struct {
    RIL_CellInfoType cellInfoType;
    int registered;
    RIL_TimeStampType timeStampType;
    uint64_t timeStamp;
    union {
        RIL_CellInfoGsm_v12 gsm;
        RIL_CellInfoCdma cdma;
        RIL_CellInfoLte_v12 lte;
        RIL_CellInfoWcdma_v12 wcdma;
        RIL_CellInfoTdscdma tdscdma;
    } CellInfo;
} RIL_CellInfo_v12;

typedef struct {
    RIL_CellInfoType cellInfoType;
    union {
        RIL_CellIdentityGsm_v12 cellIdentityGsm;
        RIL_CellIdentityWcdma_v12 cellIdentityWcdma;
        RIL_CellIdentityLte_v12 cellIdentityLte;
        RIL_CellIdentityTdscdma cellIdentityTdscdma;
        RIL_CellIdentityCdma cellIdentityCdma;
    };
} RIL_CellIdentity_v16;

typedef struct {
    RIL_RegState regState;
    RIL_RadioTechnology rat;
    int32_t cssSupported;
    int32_t roamingIndicator;
    int32_t systemIsInPrl;
    int32_t defaultRoamingIndicator;
    int32_t reasonForDenial;
    RIL_CellIdentity_v16 cellIdentity;
} RIL_VoiceRegistrationStateResponse;

typedef struct {
    RIL_RegState regState;
    RIL_RadioTechnology rat;
    int32_t reasonDataDenied;
    int32_t maxDataCalls;
    RIL_CellIdentity_v16 cellIdentity;
} RIL_DataRegistrationStateResponse;

typedef enum {
    RIL_CDMA_DISPLAY_INFO_REC,
    RIL_CDMA_CALLED_PARTY_NUMBER_INFO_REC,
    RIL_CDMA_CALLING_PARTY_NUMBER_INFO_REC,
    RIL_CDMA_CONNECTED_NUMBER_INFO_REC,
    RIL_CDMA_SIGNAL_INFO_REC,
    RIL_CDMA_REDIRECTING_NUMBER_INFO_REC,
    RIL_CDMA_LINE_CONTROL_INFO_REC,
    RIL_CDMA_EXTENDED_DISPLAY_INFO_REC,
    RIL_CDMA_T53_CLIR_INFO_REC,
    RIL_CDMA_T53_RELEASE_INFO_REC,
    RIL_CDMA_T53_AUDIO_CONTROL_INFO_REC
} RIL_CDMA_InfoRecName;

typedef struct {
    char alpha_len;
    char alpha_buf[CDMA_ALPHA_INFO_BUFFER_LENGTH];
} RIL_CDMA_DisplayInfoRecord;

typedef struct {
    char len;
    char buf[CDMA_NUMBER_INFO_BUFFER_LENGTH];
    char number_type;
    char number_plan;
    char pi;
    char si;
} RIL_CDMA_NumberInfoRecord;

typedef enum {
    RIL_REDIRECTING_REASON_UNKNOWN = 0,
    RIL_REDIRECTING_REASON_CALL_FORWARDING_BUSY = 1,
    RIL_REDIRECTING_REASON_CALL_FORWARDING_NO_REPLY = 2,
    RIL_REDIRECTING_REASON_CALLED_DTE_OUT_OF_ORDER = 9,
    RIL_REDIRECTING_REASON_CALL_FORWARDING_BY_THE_CALLED_DTE = 10,
    RIL_REDIRECTING_REASON_CALL_FORWARDING_UNCONDITIONAL = 15,
    RIL_REDIRECTING_REASON_RESERVED
} RIL_CDMA_RedirectingReason;

typedef struct {
    RIL_CDMA_NumberInfoRecord redirectingNumber;
    RIL_CDMA_RedirectingReason redirectingReason;
} RIL_CDMA_RedirectingNumberInfoRecord;

typedef struct {
    char lineCtrlPolarityIncluded;
    char lineCtrlToggle;
    char lineCtrlReverse;
    char lineCtrlPowerDenial;
} RIL_CDMA_LineControlInfoRecord;

typedef struct {
    char cause;
} RIL_CDMA_T53_CLIRInfoRecord;

typedef struct {
    char upLink;
    char downLink;
} RIL_CDMA_T53_AudioControlInfoRecord;

typedef struct {
    RIL_CDMA_InfoRecName name;
    union {
        RIL_CDMA_DisplayInfoRecord display;
        RIL_CDMA_NumberInfoRecord number;
        RIL_CDMA_SignalInfoRecord signal;
        RIL_CDMA_RedirectingNumberInfoRecord redir;
        RIL_CDMA_LineControlInfoRecord lineCtrl;
        RIL_CDMA_T53_CLIRInfoRecord clir;
        RIL_CDMA_T53_AudioControlInfoRecord audioCtrl;
    } rec;
} RIL_CDMA_InformationRecord;

#define RIL_CDMA_MAX_NUMBER_OF_INFO_RECS 10

typedef struct {
    char numberOfInfoRecs;
    RIL_CDMA_InformationRecord infoRec[RIL_CDMA_MAX_NUMBER_OF_INFO_RECS];
} RIL_CDMA_InformationRecords;

typedef struct {
    RIL_NV_Item itemID;
} RIL_NV_ReadItem;

typedef struct {
    RIL_NV_Item itemID;
    char *value;
} RIL_NV_WriteItem;

typedef enum {
    HANDOVER_STARTED = 0,
    HANDOVER_COMPLETED = 1,
    HANDOVER_FAILED = 2,
    HANDOVER_CANCELED = 3
} RIL_SrvccState;

typedef enum {
    RIL_HARDWARE_CONFIG_MODEM = 0,
    RIL_HARDWARE_CONFIG_SIM = 1
} RIL_HardwareConfig_Type;

typedef enum {
    RIL_HARDWARE_CONFIG_STATE_ENABLED = 0,
    RIL_HARDWARE_CONFIG_STATE_STANDBY = 1,
    RIL_HARDWARE_CONFIG_STATE_DISABLED = 2
} RIL_HardwareConfig_State;

typedef struct {
    int rilModel;
    uint32_t rat;
    int maxVoice;
    int maxData;
    int maxStandby;
} RIL_HardwareConfig_Modem;

typedef struct {
    char modemUuid[MAX_UUID_LENGTH];
} RIL_HardwareConfig_Sim;

typedef struct {
    RIL_HardwareConfig_Type type;
    char uuid[MAX_UUID_LENGTH];
    RIL_HardwareConfig_State state;
    union {
        RIL_HardwareConfig_Modem modem;
        RIL_HardwareConfig_Sim sim;
    } cfg;
} RIL_HardwareConfig;

typedef enum {
    SS_CFU,
    SS_CF_BUSY,
    SS_CF_NO_REPLY,
    SS_CF_NOT_REACHABLE,
    SS_CF_ALL,
    SS_CF_ALL_CONDITIONAL,
    SS_CLIP,
    SS_CLIR,
    SS_COLP,
    SS_COLR,
    SS_WAIT,
    SS_BAOC,
    SS_BAOIC,
    SS_BAOIC_EXC_HOME,
    SS_BAIC,
    SS_BAIC_ROAMING,
    SS_ALL_BARRING,
    SS_OUTGOING_BARRING,
    SS_INCOMING_BARRING
} RIL_SsServiceType;

typedef enum {
    SS_ACTIVATION,
    SS_DEACTIVATION,
    SS_INTERROGATION,
    SS_REGISTRATION,
    SS_ERASURE
} RIL_SsRequestType;

typedef enum {
    SS_ALL_TELE_AND_BEARER_SERVICES,
    SS_ALL_TELESEVICES,
    SS_TELEPHONY,
    SS_ALL_DATA_TELESERVICES,
    SS_SMS_SERVICES,
    SS_ALL_TELESERVICES_EXCEPT_SMS
} RIL_SsTeleserviceType;

#define SS_INFO_MAX 4
#define NUM_SERVICE_CLASSES 7

typedef struct {
    int numValidIndexes;
    RIL_CallForwardInfo cfInfo[NUM_SERVICE_CLASSES];
} RIL_CfData;

typedef struct {
    RIL_SsServiceType serviceType;
    RIL_SsRequestType requestType;
    RIL_SsTeleserviceType teleserviceType;
    int serviceClass;
    RIL_Errno result;
    union {
        int ssInfo[SS_INFO_MAX];
        RIL_CfData cfData;
    };
} RIL_StkCcUnsolSsResponse;

typedef enum {
    RIL_DC_POWER_STATE_LOW = 1,
    RIL_DC_POWER_STATE_MEDIUM = 2,
    RIL_DC_POWER_STATE_HIGH = 3,
    RIL_DC_POWER_STATE_UNKNOWN = INT32_MAX
} RIL_DcPowerStates;

typedef struct {
    uint64_t time;
    RIL_DcPowerStates powerState;
} RIL_DcRtInfo;

typedef struct {
    int profileId;
    char *apn;
    char *protocol;
    int authType;
    char *user;
    char *password;
    int type;
    int maxConnsTime;
    int maxConns;
    int waitTime;
    int enabled;
} RIL_DataProfileInfo;

typedef struct {
    int profileId;
    char *apn;
    char *protocol;
    char *roamingProtocol;
    int authType;
    char *user;
    char *password;
    int type;
    int maxConnsTime;
    int maxConns;
    int waitTime;
    int enabled;
    int supportedTypesBitmask;
    int bearerBitmask;
    int mtu;
    char *mvnoType;
    char *mvnoMatchData;
} RIL_DataProfileInfo_v15;

#define RIL_NUM_TX_POWER_LEVELS 5

typedef struct {
    uint32_t sleep_mode_time_ms;
    uint32_t idle_mode_time_ms;
    uint32_t tx_mode_time_ms[RIL_NUM_TX_POWER_LEVELS];
    uint32_t rx_mode_time_ms;
} RIL_ActivityStatsInfo;

typedef enum {
    RIL_APN_TYPE_UNKNOWN = 0x0,
    RIL_APN_TYPE_DEFAULT = 0x1,
    RIL_APN_TYPE_MMS = 0x2,
    RIL_APN_TYPE_SUPL = 0x4,
    RIL_APN_TYPE_DUN = 0x8,
    RIL_APN_TYPE_HIPRI = 0x10,
    RIL_APN_TYPE_FOTA = 0x20,
    RIL_APN_TYPE_IMS = 0x40,
    RIL_APN_TYPE_CBS = 0x80,
    RIL_APN_TYPE_IA = 0x100,
    RIL_APN_TYPE_EMERGENCY = 0x200,
    RIL_APN_TYPE_ALL = 0xFFFFFFFF
} RIL_ApnTypes;

typedef enum {
    RIL_DST_POWER_SAVE_MODE,
    RIL_DST_CHARGING_STATE,
    RIL_DST_LOW_DATA_EXPECTED
} RIL_DeviceStateType;

typedef enum {
    RIL_UR_SIGNAL_STRENGTH = 0x01,
    RIL_UR_FULL_NETWORK_STATE = 0x02,
    RIL_UR_DATA_CALL_DORMANCY_CHANGED = 0x04
} RIL_UnsolicitedResponseFilter;

typedef struct {
    char *aidPtr;
    int p2;
} RIL_OpenChannelParams;

typedef enum {
    RIL_ONE_SHOT = 0x01,
    RIL_PERIODIC = 0x02
} RIL_ScanType;

typedef enum {
    GERAN = 0x01,
    UTRAN = 0x02,
    EUTRAN = 0x03
} RIL_RadioAccessNetworks;

typedef enum {
    GERAN_BAND_T380 = 1,
    GERAN_BAND_T410 = 2,
    GERAN_BAND_450 = 3,
    GERAN_BAND_480 = 4,
    GERAN_BAND_710 = 5,
    GERAN_BAND_750 = 6,
    GERAN_BAND_T810 = 7,
    GERAN_BAND_850 = 8,
    GERAN_BAND_P900 = 9,
    GERAN_BAND_E900 = 10,
    GERAN_BAND_R900 = 11,
    GERAN_BAND_DCS1800 = 12,
    GERAN_BAND_PCS1900 = 13,
    GERAN_BAND_ER900 = 14
} RIL_GeranBands;

typedef enum {
    UTRAN_BAND_1 = 1,
    UTRAN_BAND_2 = 2,
    UTRAN_BAND_3 = 3,
    UTRAN_BAND_4 = 4,
    UTRAN_BAND_5 = 5,
    UTRAN_BAND_6 = 6,
    UTRAN_BAND_7 = 7,
    UTRAN_BAND_8 = 8,
    UTRAN_BAND_9 = 9,
    UTRAN_BAND_10 = 10,
    UTRAN_BAND_11 = 11,
    UTRAN_BAND_12 = 12,
    UTRAN_BAND_13 = 13,
    UTRAN_BAND_14 = 14,
    UTRAN_BAND_19 = 19,
    UTRAN_BAND_20 = 20,
    UTRAN_BAND_21 = 21,
    UTRAN_BAND_22 = 22,
    UTRAN_BAND_25 = 25,
    UTRAN_BAND_26 = 26
} RIL_UtranBands;

typedef enum {
    EUTRAN_BAND_1 = 1,
    EUTRAN_BAND_2 = 2,
    EUTRAN_BAND_3 = 3,
    EUTRAN_BAND_4 = 4,
    EUTRAN_BAND_5 = 5,
    EUTRAN_BAND_6 = 6,
    EUTRAN_BAND_7 = 7,
    EUTRAN_BAND_8 = 8,
    EUTRAN_BAND_9 = 9,
    EUTRAN_BAND_10 = 10,
    EUTRAN_BAND_11 = 11,
    EUTRAN_BAND_12 = 12,
    EUTRAN_BAND_13 = 13,
    EUTRAN_BAND_14 = 14,
    EUTRAN_BAND_17 = 17,
    EUTRAN_BAND_18 = 18,
    EUTRAN_BAND_19 = 19,
    EUTRAN_BAND_20 = 20,
    EUTRAN_BAND_21 = 21,
    EUTRAN_BAND_22 = 22,
    EUTRAN_BAND_23 = 23,
    EUTRAN_BAND_24 = 24,
    EUTRAN_BAND_25 = 25,
    EUTRAN_BAND_26 = 26,
    EUTRAN_BAND_27 = 27,
    EUTRAN_BAND_28 = 28,
    EUTRAN_BAND_30 = 30,
    EUTRAN_BAND_31 = 31,
    EUTRAN_BAND_33 = 33,
    EUTRAN_BAND_34 = 34,
    EUTRAN_BAND_35 = 35,
    EUTRAN_BAND_36 = 36,
    EUTRAN_BAND_37 = 37,
    EUTRAN_BAND_38 = 38,
    EUTRAN_BAND_39 = 39,
    EUTRAN_BAND_40 = 40,
    EUTRAN_BAND_41 = 41,
    EUTRAN_BAND_42 = 42,
    EUTRAN_BAND_43 = 43,
    EUTRAN_BAND_44 = 44,
    EUTRAN_BAND_45 = 45,
    EUTRAN_BAND_46 = 46,
    EUTRAN_BAND_47 = 47,
    EUTRAN_BAND_48 = 48,
    EUTRAN_BAND_65 = 65,
    EUTRAN_BAND_66 = 66,
    EUTRAN_BAND_68 = 68,
    EUTRAN_BAND_70 = 70
} RIL_EutranBands;

typedef struct {
    RIL_RadioAccessNetworks radio_access_network;
    union {
        RIL_GeranBands geran_bands[MAX_BANDS];
        RIL_UtranBands utran_bands[MAX_BANDS];
        RIL_EutranBands eutran_bands[MAX_BANDS];
    } bands;
    uint32_t channels[MAX_CHANNELS];
} RIL_RadioAccessSpecifier;

typedef struct {
    RIL_ScanType type;
    RIL_RadioAccessSpecifier specifiers[MAX_RADIO_ACCESS_NETWORKS];
} RIL_NetworkScanRequest;

typedef enum {
    PARTIAL = 0x01,
    COMPLETE = 0x02
} RIL_ScanStatus;

typedef struct {
    RIL_ScanStatus status;
    uint32_t network_infos_length;
    RIL_CellInfo *network_infos;
} RIL_NetworkScanResult;

#define RIL_REQUEST_GET_SIM_STATUS 1
#define RIL_REQUEST_ENTER_SIM_PIN 2
#define RIL_REQUEST_ENTER_SIM_PUK 3
#define RIL_REQUEST_ENTER_SIM_PIN2 4
#define RIL_REQUEST_ENTER_SIM_PUK2 5
#define RIL_REQUEST_CHANGE_SIM_PIN 6
#define RIL_REQUEST_CHANGE_SIM_PIN2 7
#define RIL_REQUEST_ENTER_NETWORK_DEPERSONALIZATION 8
#define RIL_REQUEST_GET_CURRENT_CALLS 9
#define RIL_REQUEST_DIAL 10
#define RIL_REQUEST_GET_IMSI 11
#define RIL_REQUEST_HANGUP 12
#define RIL_REQUEST_HANGUP_WAITING_OR_BACKGROUND 13
#define RIL_REQUEST_HANGUP_FOREGROUND_RESUME_BACKGROUND 14
#define RIL_REQUEST_SWITCH_WAITING_OR_HOLDING_AND_ACTIVE 15
#define RIL_REQUEST_SWITCH_HOLDING_AND_ACTIVE 15
#define RIL_REQUEST_CONFERENCE 16
#define RIL_REQUEST_UDUB 17
#define RIL_REQUEST_LAST_CALL_FAIL_CAUSE 18
#define RIL_REQUEST_SIGNAL_STRENGTH 19
#define RIL_REQUEST_VOICE_REGISTRATION_STATE 20
#define RIL_REQUEST_DATA_REGISTRATION_STATE 21
#define RIL_REQUEST_OPERATOR 22
#define RIL_REQUEST_RADIO_POWER 23
#define RIL_REQUEST_DTMF 24
#define RIL_REQUEST_SEND_SMS 25
#define RIL_REQUEST_SEND_SMS_EXPECT_MORE 26
#define RIL_REQUEST_SETUP_DATA_CALL 27
#define RIL_REQUEST_SIM_IO 28
#define RIL_REQUEST_SEND_USSD 29
#define RIL_REQUEST_CANCEL_USSD 30
#define RIL_REQUEST_GET_CLIR 31
#define RIL_REQUEST_SET_CLIR 32
#define RIL_REQUEST_QUERY_CALL_FORWARD_STATUS 33
#define RIL_REQUEST_SET_CALL_FORWARD 34
#define RIL_REQUEST_QUERY_CALL_WAITING 35
#define RIL_REQUEST_SET_CALL_WAITING 36
#define RIL_REQUEST_SMS_ACKNOWLEDGE 37
#define RIL_REQUEST_GET_IMEI 38
#define RIL_REQUEST_GET_IMEISV 39
#define RIL_REQUEST_ANSWER 40
#define RIL_REQUEST_DEACTIVATE_DATA_CALL 41
#define RIL_REQUEST_QUERY_FACILITY_LOCK 42
#define RIL_REQUEST_SET_FACILITY_LOCK 43
#define RIL_REQUEST_CHANGE_BARRING_PASSWORD 44
#define RIL_REQUEST_QUERY_NETWORK_SELECTION_MODE 45
#define RIL_REQUEST_SET_NETWORK_SELECTION_AUTOMATIC 46
#define RIL_REQUEST_SET_NETWORK_SELECTION_MANUAL 47
#define RIL_REQUEST_QUERY_AVAILABLE_NETWORKS 48
#define RIL_REQUEST_DTMF_START 49
#define RIL_REQUEST_DTMF_STOP 50
#define RIL_REQUEST_BASEBAND_VERSION 51
#define RIL_REQUEST_SEPARATE_CONNECTION 52
#define RIL_REQUEST_SET_MUTE 53
#define RIL_REQUEST_GET_MUTE 54
#define RIL_REQUEST_QUERY_CLIP 55
#define RIL_REQUEST_LAST_DATA_CALL_FAIL_CAUSE 56
#define RIL_REQUEST_DATA_CALL_LIST 57
#define RIL_REQUEST_RESET_RADIO 58
#define RIL_REQUEST_OEM_HOOK_RAW 59
#define RIL_REQUEST_OEM_HOOK_STRINGS 60
#define RIL_REQUEST_SCREEN_STATE 61
#define RIL_REQUEST_SET_SUPP_SVC_NOTIFICATION 62
#define RIL_REQUEST_WRITE_SMS_TO_SIM 63
#define RIL_REQUEST_DELETE_SMS_ON_SIM 64
#define RIL_REQUEST_SET_BAND_MODE 65
#define RIL_REQUEST_QUERY_AVAILABLE_BAND_MODE 66
#define RIL_REQUEST_STK_GET_PROFILE 67
#define RIL_REQUEST_STK_SET_PROFILE 68
#define RIL_REQUEST_STK_SEND_ENVELOPE_COMMAND 69
#define RIL_REQUEST_STK_SEND_TERMINAL_RESPONSE 70
#define RIL_REQUEST_STK_HANDLE_CALL_SETUP_REQUESTED_FROM_SIM 71
#define RIL_REQUEST_EXPLICIT_CALL_TRANSFER 72
#define RIL_REQUEST_SET_PREFERRED_NETWORK_TYPE 73
#define RIL_REQUEST_GET_PREFERRED_NETWORK_TYPE 74
#define RIL_REQUEST_GET_NEIGHBORING_CELL_IDS 75
#define RIL_REQUEST_SET_LOCATION_UPDATES 76
#define RIL_REQUEST_CDMA_SET_SUBSCRIPTION_SOURCE 77
#define RIL_REQUEST_CDMA_SET_ROAMING_PREFERENCE 78
#define RIL_REQUEST_CDMA_QUERY_ROAMING_PREFERENCE 79
#define RIL_REQUEST_SET_TTY_MODE 80
#define RIL_REQUEST_QUERY_TTY_MODE 81
#define RIL_REQUEST_CDMA_SET_PREFERRED_VOICE_PRIVACY_MODE 82
#define RIL_REQUEST_CDMA_QUERY_PREFERRED_VOICE_PRIVACY_MODE 83
#define RIL_REQUEST_CDMA_FLASH 84
#define RIL_REQUEST_CDMA_BURST_DTMF 85
#define RIL_REQUEST_CDMA_VALIDATE_AND_WRITE_AKEY 86
#define RIL_REQUEST_CDMA_SEND_SMS 87
#define RIL_REQUEST_CDMA_SMS_ACKNOWLEDGE 88
#define RIL_REQUEST_GSM_GET_BROADCAST_SMS_CONFIG 89
#define RIL_REQUEST_GSM_SET_BROADCAST_SMS_CONFIG 90
#define RIL_REQUEST_GSM_SMS_BROADCAST_ACTIVATION 91
#define RIL_REQUEST_CDMA_GET_BROADCAST_SMS_CONFIG 92
#define RIL_REQUEST_CDMA_SET_BROADCAST_SMS_CONFIG 93
#define RIL_REQUEST_CDMA_SMS_BROADCAST_ACTIVATION 94
#define RIL_REQUEST_CDMA_SUBSCRIPTION 95
#define RIL_REQUEST_CDMA_WRITE_SMS_TO_RUIM 96
#define RIL_REQUEST_CDMA_DELETE_SMS_ON_RUIM 97
#define RIL_REQUEST_DEVICE_IDENTITY 98
#define RIL_REQUEST_EXIT_EMERGENCY_CALLBACK_MODE 99
#define RIL_REQUEST_GET_SMSC_ADDRESS 100
#define RIL_REQUEST_SET_SMSC_ADDRESS 101
#define RIL_REQUEST_REPORT_SMS_MEMORY_STATUS 102
#define RIL_REQUEST_REPORT_STK_SERVICE_IS_RUNNING 103
#define RIL_REQUEST_CDMA_GET_SUBSCRIPTION_SOURCE 104
#define RIL_REQUEST_ISIM_AUTHENTICATION 105
#define RIL_REQUEST_ACKNOWLEDGE_INCOMING_GSM_SMS_WITH_PDU 106
#define RIL_REQUEST_STK_SEND_ENVELOPE_WITH_STATUS 107
#define RIL_REQUEST_VOICE_RADIO_TECH 108
#define RIL_REQUEST_GET_CELL_INFO_LIST 109
#define RIL_REQUEST_SET_UNSOL_CELL_INFO_LIST_RATE 110
#define RIL_REQUEST_SET_INITIAL_ATTACH_APN 111
#define RIL_REQUEST_IMS_REGISTRATION_STATE 112
#define RIL_REQUEST_IMS_SEND_SMS 113
#define RIL_REQUEST_SIM_TRANSMIT_APDU_BASIC 114
#define RIL_REQUEST_SIM_OPEN_CHANNEL 115
#define RIL_REQUEST_SIM_CLOSE_CHANNEL 116
#define RIL_REQUEST_SIM_TRANSMIT_APDU_CHANNEL 117
#define RIL_REQUEST_NV_READ_ITEM 118
#define RIL_REQUEST_NV_WRITE_ITEM 119
#define RIL_REQUEST_NV_WRITE_CDMA_PRL 120
#define RIL_REQUEST_NV_RESET_CONFIG 121
#define RIL_REQUEST_SET_UICC_SUBSCRIPTION 122
#define RIL_REQUEST_ALLOW_DATA 123
#define RIL_REQUEST_GET_HARDWARE_CONFIG 124
#define RIL_REQUEST_SIM_AUTHENTICATION 125
#define RIL_REQUEST_GET_DC_RT_INFO 126
#define RIL_REQUEST_SET_DC_RT_INFO_RATE 127
#define RIL_REQUEST_SET_DATA_PROFILE 128
#define RIL_REQUEST_SHUTDOWN 129
#define RIL_REQUEST_GET_RADIO_CAPABILITY 130
#define RIL_REQUEST_SET_RADIO_CAPABILITY 131
#define RIL_REQUEST_START_LCE 132
#define RIL_REQUEST_STOP_LCE 133
#define RIL_REQUEST_PULL_LCEDATA 134
#define RIL_REQUEST_GET_ACTIVITY_INFO 135
#define RIL_REQUEST_SET_CARRIER_RESTRICTIONS 136
#define RIL_REQUEST_GET_CARRIER_RESTRICTIONS 137
#define RIL_REQUEST_SEND_DEVICE_STATE 138
#define RIL_REQUEST_SET_UNSOLICITED_RESPONSE_FILTER 139
#define RIL_REQUEST_SET_SIM_CARD_POWER 140
#define RIL_REQUEST_SET_CARRIER_INFO_IMSI_ENCRYPTION 141
#define RIL_REQUEST_START_NETWORK_SCAN 142
#define RIL_REQUEST_STOP_NETWORK_SCAN 143

#define RIL_RESPONSE_ACKNOWLEDGEMENT 800

#define RIL_UNSOL_RESPONSE_BASE 1000
#define RIL_UNSOL_RESPONSE_RADIO_STATE_CHANGED 1000
#define RIL_UNSOL_RESPONSE_CALL_STATE_CHANGED 1001
#define RIL_UNSOL_RESPONSE_VOICE_NETWORK_STATE_CHANGED 1002
#define RIL_UNSOL_RESPONSE_NEW_SMS 1003
#define RIL_UNSOL_RESPONSE_NEW_SMS_STATUS_REPORT 1004
#define RIL_UNSOL_RESPONSE_NEW_SMS_ON_SIM 1005
#define RIL_UNSOL_ON_USSD 1006
#define RIL_UNSOL_ON_USSD_REQUEST 1007
#define RIL_UNSOL_NITZ_TIME_RECEIVED 1008
#define RIL_UNSOL_SIGNAL_STRENGTH 1009
#define RIL_UNSOL_DATA_CALL_LIST_CHANGED 1010
#define RIL_UNSOL_SUPP_SVC_NOTIFICATION 1011
#define RIL_UNSOL_STK_SESSION_END 1012
#define RIL_UNSOL_STK_PROACTIVE_COMMAND 1013
#define RIL_UNSOL_STK_EVENT_NOTIFY 1014
#define RIL_UNSOL_STK_CALL_SETUP 1015
#define RIL_UNSOL_SIM_SMS_STORAGE_FULL 1016
#define RIL_UNSOL_SIM_REFRESH 1017
#define RIL_UNSOL_CALL_RING 1018
#define RIL_UNSOL_RESPONSE_SIM_STATUS_CHANGED 1019
#define RIL_UNSOL_RESPONSE_CDMA_NEW_SMS 1020
#define RIL_UNSOL_RESPONSE_NEW_BROADCAST_SMS 1021
#define RIL_UNSOL_CDMA_RUIM_SMS_STORAGE_FULL 1022
#define RIL_UNSOL_RESTRICTED_STATE_CHANGED 1023
#define RIL_UNSOL_ENTER_EMERGENCY_CALLBACK_MODE 1024
#define RIL_UNSOL_CDMA_CALL_WAITING 1025
#define RIL_UNSOL_CDMA_OTA_PROVISION_STATUS 1026
#define RIL_UNSOL_CDMA_INFO_REC 1027
#define RIL_UNSOL_OEM_HOOK_RAW 1028
#define RIL_UNSOL_RINGBACK_TONE 1029
#define RIL_UNSOL_RESEND_INCALL_MUTE 1030
#define RIL_UNSOL_CDMA_SUBSCRIPTION_SOURCE_CHANGED 1031
#define RIL_UNSOL_CDMA_PRL_CHANGED 1032
#define RIL_UNSOL_EXIT_EMERGENCY_CALLBACK_MODE 1033
#define RIL_UNSOL_RIL_CONNECTED 1034
#define RIL_UNSOL_VOICE_RADIO_TECH_CHANGED 1035
#define RIL_UNSOL_CELL_INFO_LIST 1036
#define RIL_UNSOL_RESPONSE_IMS_NETWORK_STATE_CHANGED 1037
#define RIL_UNSOL_UICC_SUBSCRIPTION_STATUS_CHANGED 1038
#define RIL_UNSOL_SRVCC_STATE_NOTIFY 1039
#define RIL_UNSOL_HARDWARE_CONFIG_CHANGED 1040
#define RIL_UNSOL_DC_RT_INFO_CHANGED 1041
#define RIL_UNSOL_RADIO_CAPABILITY 1042
#define RIL_UNSOL_ON_SS 1043
#define RIL_UNSOL_STK_CC_ALPHA_NOTIFY 1044
#define RIL_UNSOL_LCEDATA_RECV 1045
#define RIL_UNSOL_PCO_DATA 1046
#define RIL_UNSOL_MODEM_RESTART 1047
#define RIL_UNSOL_CARRIER_INFO_IMSI_ENCRYPTION 1048
#define RIL_UNSOL_NETWORK_SCAN_RESULT 1049

#if defined(ANDROID_MULTI_SIM)
typedef void (*RIL_RequestFunc)(int request, void *data,
                                size_t datalen, RIL_Token t, RIL_SOCKET_ID socket_id);
typedef RIL_RadioState (*RIL_RadioStateRequest)(RIL_SOCKET_ID socket_id);
#else
typedef void (*RIL_RequestFunc)(int request, void *data,
                                size_t datalen, RIL_Token t);
typedef RIL_RadioState (*RIL_RadioStateRequest)();
#endif

typedef void (*RIL_RequestFuncSocket)(int request, void *data,
                                      size_t datalen, RIL_Token t, RIL_SOCKET_ID socket_id);
typedef RIL_RadioState (*RIL_RadioStateRequestSocket)(RIL_SOCKET_ID socket_id);
typedef int (*RIL_Supports)(int requestCode);
typedef void (*RIL_Cancel)(RIL_Token t);
typedef void (*RIL_TimedCallback)(void *param);
typedef const char *(*RIL_GetVersion)(void);

typedef struct {
    int version;
    RIL_RequestFunc onRequest;
    RIL_RadioStateRequest onStateRequest;
    RIL_Supports supports;
    RIL_Cancel onCancel;
    RIL_GetVersion getVersion;
} RIL_RadioFunctions;

typedef struct {
    int version;
    RIL_RequestFuncSocket onRequest;
    RIL_RadioStateRequestSocket onStateRequest;
    RIL_Supports supports;
    RIL_Cancel onCancel;
    RIL_GetVersion getVersion;
} RIL_RadioFunctionsSocket;

typedef struct {
    char *apn;
    char *protocol;
    int authtype;
    char *username;
    char *password;
    char *operatorNumeric;
    int canHandleIms;
    char **dualApnPlmnList;
} RIL_InitialAttachApn;

typedef struct {
    char *apn;
    char *protocol;
    char *roamingProtocol;
    int authtype;
    char *username;
    char *password;
    int supportedTypesBitmask;
    int bearerBitmask;
    int modemCognitive;
    int mtu;
    char *mvnoType;
    char *mvnoMatchData;
} RIL_InitialAttachApn_v15;

typedef struct {
    int authContext;
    char *authData;
    char *aid;
} RIL_SimAuthentication;

typedef struct {
    int cid;
    char *bearer_proto;
    int pco_id;
    int contents_length;
    char *contents;
} RIL_PCO_Data;

struct RIL_EnvSocket {
    void (*OnRequestComplete)(RIL_Token t, RIL_Errno e,
                              void *response, size_t responselen);
    void (*OnUnsolicitedResponse)(int unsolResponse, const void *data,
                                  size_t datalen, RIL_SOCKET_ID socket_id);
    void (*RequestTimedCallback)(RIL_TimedCallback callback,
                                 void *param, const struct timeval *relativeTime);
    void (*RequestProxyTimedCallback)(RIL_TimedCallback callback, void *param,
                                      const struct timeval *relativeTime, int proxyId);
    RILChannelId (*QueryMyChannelId)(RIL_Token t);
    int (*QueryMyProxyIdByThread)();
};

struct RIL_Env {
    void (*OnRequestComplete)(RIL_Token t, RIL_Errno e,
                              void *response, size_t responselen);
#if defined(ANDROID_MULTI_SIM)
    void (*OnUnsolicitedResponse)(int unsolResponse, const void *data,
                                  size_t datalen, RIL_SOCKET_ID socket_id);
#else
    void (*OnUnsolicitedResponse)(int unsolResponse, const void *data,
                                  size_t datalen);
#endif
    void (*RequestTimedCallback)(RIL_TimedCallback callback,
                                 void *param, const struct timeval *relativeTime);
    void (*RequestProxyTimedCallback)(RIL_TimedCallback callback, void *param,
                                      const struct timeval *relativeTime, int proxyId);
    RILChannelId (*QueryMyChannelId)(RIL_Token t);
    int (*QueryMyProxyIdByThread)();
};

#ifdef RIL_SHLIB
const RIL_RadioFunctions *RIL_Init(const struct RIL_Env *env, int argc, char **argv);
const RIL_RadioFunctionsSocket *RIL_InitSocket(const struct RIL_EnvSocket *env, int argc, char **argv);
const RIL_RadioFunctions *RIL_SAP_Init(const struct RIL_Env *env, int argc, char **argv);
#else
void RIL_registerSocket(const RIL_RadioFunctionsSocket *callbacks);
void RIL_register(const RIL_RadioFunctions *callbacks);
void rilc_thread_pool();
void RIL_onRequestComplete(RIL_Token t, RIL_Errno e,
                           void *response, size_t responselen);
void RIL_onRequestAck(RIL_Token t);
#if defined(ANDROID_MULTI_SIM)
void RIL_onUnsolicitedResponse(int unsolResponse, const void *data,
                               size_t datalen, RIL_SOCKET_ID socket_id);
#else
void RIL_onUnsolicitedResponse(int unsolResponse, const void *data,
                               size_t datalen);
#endif
void RIL_onUnsolicitedResponseSocket(int unsolResponse, const void *data,
                                     size_t datalen, RIL_SOCKET_ID socket_id);
void RIL_requestTimedCallback(RIL_TimedCallback callback,
                              void *param, const struct timeval *relativeTime);
#endif /* RIL_SHLIB */

#ifdef __cplusplus
}
#endif

#endif /* ANDROID_RIL_H */
