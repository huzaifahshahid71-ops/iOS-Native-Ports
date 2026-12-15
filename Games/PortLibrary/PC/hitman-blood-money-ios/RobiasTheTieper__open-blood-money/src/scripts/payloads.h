#ifndef OPENBLOOD_SCRIPTS_PAYLOADS_H
#define OPENBLOOD_SCRIPTS_PAYLOADS_H

#include "openblood/decompiled.h"

typedef struct {
    s32 friskTarget;
    u8 friskAccessGranted;
    u8 unknown5[3];
} MSG_accessgranted_Payload;
typedef char check_msg_accessgranted_payload[(sizeof(void *) != 4 || sizeof(MSG_accessgranted_Payload) == 0x8) ? 1 : -1];

typedef struct {
    const char *animName;
} MSG_actorhurt_Payload;
typedef char check_msg_actorhurt_payload[(sizeof(void *) != 4 || sizeof(MSG_actorhurt_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 bombRef;
} MSG_bombthrownevent_Payload;
typedef char check_msg_bombthrownevent_payload[(sizeof(void *) != 4 || sizeof(MSG_bombthrownevent_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 utilityBox;
} MSG_breakutilbox_Payload;
typedef char check_msg_breakutilbox_payload[(sizeof(void *) != 4 || sizeof(MSG_breakutilbox_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u32 enteringObject;
} MSG_checkdistanceenter_Payload;
typedef char check_msg_checkdistanceenter_payload[(sizeof(void *) != 4 || sizeof(MSG_checkdistanceenter_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 id;
    s32 type;
    v3 position;
} MSG_decalvisible_Payload;
typedef char check_msg_decalvisible_payload[sizeof(MSG_decalvisible_Payload) == 0x14 ? 1 : -1];

typedef struct {
    u32 prey;
} MSG_dinnerisserved_Payload;
typedef char check_msg_dinnerisserved_payload[(sizeof(void *) != 4 || sizeof(MSG_dinnerisserved_Payload) == 0x4) ? 1 : -1];

typedef struct {
    REF protector;
} MSG_doorprotect_Payload;

typedef struct {
    s32 door;
    s32 opener;
} MSG_doorprotectopen_Payload;
typedef char check_msg_doorprotectopen_payload[(sizeof(void *) != 4 || sizeof(MSG_doorprotectopen_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 requester;
    u8 hasGlass;
    u8 unknown5[3];
} MSG_ev_giveglass_Payload;
typedef char check_msg_ev_giveglass_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_giveglass_Payload) == 0x8) ? 1 : -1];

typedef struct {
    u8 pyroEffectsActive;
    u8 unknown1[3];
} MSG_ev_m11pyroeffectsactive_Payload;
typedef char check_msg_ev_m11pyroeffectsactive_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyroeffectsactive_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 bunnyCaller;
} MSG_evm02_cometogrotho_Payload;
typedef char check_msg_evm02_cometogrotho_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_cometogrotho_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 drinkGlass;
} MSG_evm02_drinkserved_Payload;
typedef char check_msg_evm02_drinkserved_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_drinkserved_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 inJacuzzi;
    u8 unknown1[3];
} MSG_evm02_govsoninjacuzzi_Payload;
typedef char check_msg_evm02_govsoninjacuzzi_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_govsoninjacuzzi_Payload) == 0x4) ? 1 : -1];

typedef struct {
    ScriptBool accepted;
    u8 unknown1[3];
} MSG_evm02_grothocallresponse_Payload;
typedef char check_msg_evm02_grothocallresponse_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_grothocallresponse_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u32 requester;
} MSG_evm02_ispatallowed_Payload;
typedef char check_msg_evm02_ispatallowed_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_ispatallowed_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 partyActive;
    u8 unknown1[3];
    s32 controller;
} MSG_evm02_partycontroller_init_Payload;
typedef char check_msg_evm02_partycontroller_init_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_partycontroller_init_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 patTargetBunny;
} MSG_evm02_patbunny_Payload;
typedef char check_msg_evm02_patbunny_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_patbunny_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 allowed;
    u8 unknown1[3];
} MSG_evm02_patresponse_Payload;
typedef char check_msg_evm02_patresponse_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_patresponse_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 allowed;
    u8 unknown1[3];
} MSG_evm02_photoresponse_Payload;
typedef char check_msg_evm02_photoresponse_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_photoresponse_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u32 photographer2;
    s32 poseSpot;
} MSG_evm02_phototime_Payload;
typedef char check_msg_evm02_phototime_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_phototime_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 drinkRecipient;
} MSG_evm02_servedrink_Payload;
typedef char check_msg_evm02_servedrink_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_servedrink_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 guestServeRequested;
    u8 unknown1[3];
    s32 drinkGuest;
} MSG_evm02_serveguestreq_Payload;
typedef char check_msg_evm02_serveguestreq_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_serveguestreq_Payload) == 0x8) ? 1 : -1];

typedef struct {
    u8 unknown0[4];
    s32 topicIndex;
} MSG_evm02_viptalk_Payload;
typedef char check_msg_evm02_viptalk_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_viptalk_Payload) == 0x8) ? 1 : -1];

typedef struct {
    u8 isShot;
    u8 unknown1[3];
} MSG_evm03_actorshotsinger_Payload;
typedef char check_msg_evm03_actorshotsinger_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_actorshotsinger_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 requestNumber;
    u8 unknown1[3];
} MSG_evm03_choreographerasksactors_Payload;
typedef char check_msg_evm03_choreographerasksactors_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_choreographerasksactors_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 dialogState;
    u8 dialogSubstate;
    u8 unknown2[2];
} MSG_evm03_dialogbodyguards_Payload;
typedef char check_msg_evm03_dialogbodyguards_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_dialogbodyguards_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 dialogState;
    u8 unknown1[3];
} MSG_evm03_dialogchoreactor_Payload;
typedef char check_msg_evm03_dialogchoreactor_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_dialogchoreactor_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 dialogId;
    u8 lineIndex;
    u8 maxLines;
    u8 unknown3;
} MSG_evm03_dialogchoreassis_Payload;
typedef char check_msg_evm03_dialogchoreassis_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_dialogchoreassis_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 hitmanPlayingMauser;
    u8 unknown1[3];
} MSG_evm03_hmplayingmauseractor_Payload;
typedef char check_msg_evm03_hmplayingmauseractor_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_hmplayingmauseractor_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 hitmanPlayingActor;
    u8 unknown1[3];
} MSG_evm03_hmplayingoneoftheactors_Payload;
typedef char check_msg_evm03_hmplayingoneoftheactors_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_hmplayingoneoftheactors_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 shootingLegal;
    u8 unknown1[3];
} MSG_evm03_legalforhmtoshootnow_Payload;
typedef char check_msg_evm03_legalforhmtoshootnow_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_legalforhmtoshootnow_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 deathWitnessed;
    u8 unknown1[3];
} MSG_evm03_operaguarddeadoperasinger_Payload;
typedef char check_msg_evm03_operaguarddeadoperasinger_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_operaguarddeadoperasinger_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 moveEnabled;
    u8 unknown1[3];
} MSG_evm03_rehearsal_Payload;
typedef char check_msg_evm03_rehearsal_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_rehearsal_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 touristIndex;
} MSG_evm10_atpoint_Payload;
typedef char check_msg_evm10_atpoint_payload[(sizeof(void *) != 4 || sizeof(MSG_evm10_atpoint_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 pointIndex;
} MSG_evm10_comesowecantakepicture_Payload;
typedef char check_msg_evm10_comesowecantakepicture_payload[(sizeof(void *) != 4 || sizeof(MSG_evm10_comesowecantakepicture_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 touristIndex;
} MSG_evm10_readyforpicture_Payload;
typedef char check_msg_evm10_readyforpicture_payload[(sizeof(void *) != 4 || sizeof(MSG_evm10_readyforpicture_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s8 agentDialogLine;
    u8 unknown1[3];
} MSG_evm11_agentdialog_Payload;
typedef char check_msg_evm11_agentdialog_payload[(sizeof(void *) != 4 || sizeof(MSG_evm11_agentdialog_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 enabled;
    u8 unknown1[3];
} MSG_evm11_dual_controlenvironmentlight_Payload;
typedef char check_msg_evm11_dual_controlenvironmentlight_payload[(sizeof(void *) != 4 || sizeof(MSG_evm11_dual_controlenvironmentlight_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 zoneIndex;
    u8 enabled;
    u8 unknown2[2];
} MSG_evm11_dual_controlspotlight_Payload;
typedef char check_msg_evm11_dual_controlspotlight_payload[(sizeof(void *) != 4 || sizeof(MSG_evm11_dual_controlspotlight_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 strikingOutGuy;
    u8 unknown1[3];
    s32 target;
} MSG_evm11_guystrikingout_Payload;
typedef char check_msg_evm11_guystrikingout_payload[(sizeof(void *) != 4 || sizeof(MSG_evm11_guystrikingout_Payload) == 0x8) ? 1 : -1];

typedef struct {
    u8 karaokeOn;
    u8 unknown1[3];
} MSG_evm11_karaokeonnow_Payload;
typedef char check_msg_evm11_karaokeonnow_payload[(sizeof(void *) != 4 || sizeof(MSG_evm11_karaokeonnow_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 isDone;
    u8 unknown1[3];
} MSG_evm11_pyrodone_Payload;
typedef char check_msg_evm11_pyrodone_payload[(sizeof(void *) != 4 || sizeof(MSG_evm11_pyrodone_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 pyroShowOn;
    u8 unknown1[3];
} MSG_evm11_pyroshowonnow_Payload;
typedef char check_msg_evm11_pyroshowonnow_payload[(sizeof(void *) != 4 || sizeof(MSG_evm11_pyroshowonnow_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 attackStyle;
} MSG_fightcontroller_changeattackstyle_Payload;
typedef char check_msg_fightcontroller_changeattackstyle_payload[(sizeof(void *) != 4 || sizeof(MSG_fightcontroller_changeattackstyle_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} MSG_fightcontroller_changeposition_Payload;
typedef char check_msg_fightcontroller_changeposition_payload[(sizeof(void *) != 4 || sizeof(MSG_fightcontroller_changeposition_Payload) == 0xc) ? 1 : -1];

typedef struct {
    u8 active;
    u8 unknown1[3];
    s32 alarmTarget;
} MSG_firealarm_Payload;
typedef char check_msg_firealarm_payload[(sizeof(void *) != 4 || sizeof(MSG_firealarm_Payload) == 0x8) ? 1 : -1];

typedef struct {
    REF target;
    u8 accepted;
} MSG_helprequestaccepted_Payload;
typedef char check_msg_helprequestaccepted_payload[(sizeof(void *) != 4 || sizeof(MSG_helprequestaccepted_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 hitObject;
} MSG_hm3hitobject_Payload;
typedef char check_msg_hm3hitobject_payload[(sizeof(void *) != 4 || sizeof(MSG_hm3hitobject_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 item;
    s32 trayObject;
} MSG_itemplaced_Payload;
typedef char check_msg_itemplaced_payload[(sizeof(void *) != 4 || sizeof(MSG_itemplaced_Payload) == 0x8) ? 1 : -1];

typedef struct {
    ScriptState *thread;
} MSG_killthread_Payload;
typedef char check_msg_killthread_payload[(sizeof(void *) != 4 || sizeof(MSG_killthread_Payload) == 0x4) ? 1 : -1];

typedef struct {
    REF actors[8];
    REF lightSwitches[8];
    s32 setting;
} MSG_levelctrl_lightswitchchanged_Payload;
typedef char check_msg_levelctrl_lightswitchchanged_payload[(sizeof(MSG_levelctrl_lightswitchchanged_Payload) == 0x44 &&
                                                                SC_MEMBER_OFFSET(MSG_levelctrl_lightswitchchanged_Payload, lightSwitches) == 0x20 &&
                                                                SC_MEMBER_OFFSET(MSG_levelctrl_lightswitchchanged_Payload, setting) == 0x40)
        ? 1
        : -1];

typedef struct {
    s32 lightSwitch;
} MSG_lightbroken_Payload;
typedef char check_msg_lightbroken_payload[(sizeof(void *) != 4 || sizeof(MSG_lightbroken_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 lightSwitch;
    u8 isOn;
    u8 unknown5[3];
} MSG_lightswitchchanged_Payload;
typedef char check_msg_lightswitchchanged_payload[(sizeof(void *) != 4 || sizeof(MSG_lightswitchchanged_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 animId;
} MSG_lnkanimend_Payload;
typedef char check_msg_lnkanimend_payload[(sizeof(void *) != 4 || sizeof(MSG_lnkanimend_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 count;
    u32 receiver;
} MSG_m01_touristcount_Payload;
typedef char check_msg_m01_touristcount_payload[(sizeof(void *) != 4 || sizeof(MSG_m01_touristcount_Payload) == 0x8) ? 1 : -1];

typedef struct {
    u16 tourPoint;
    u8 unknown2[2];
} MSG_m03_nexttourpoint_Payload;
typedef char check_msg_m03_nexttourpoint_payload[(sizeof(void *) != 4 || sizeof(MSG_m03_nexttourpoint_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 rewardItem;
} MSG_m04_settargetphoto_Payload;
typedef char check_msg_m04_settargetphoto_payload[(sizeof(void *) != 4 || sizeof(MSG_m04_settargetphoto_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 raymondLocation;
} MSG_m06_raymondat_Payload;
typedef char check_msg_m06_raymondat_payload[(sizeof(void *) != 4 || sizeof(MSG_m06_raymondat_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 activeSpeechId;
} MSG_m06_walkiespeechref_Payload;
typedef char check_msg_m06_walkiespeechref_payload[(sizeof(void *) != 4 || sizeof(MSG_m06_walkiespeechref_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 step;
    u8 unknown1[3];
} MSG_m09_ceremonyspeech_Payload;
typedef char check_msg_m09_ceremonyspeech_payload[(sizeof(void *) != 4 || sizeof(MSG_m09_ceremonyspeech_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u32 geom;
} MSG_m09_comegetemptyglass_Payload;
typedef char check_msg_m09_comegetemptyglass_payload[(sizeof(void *) != 4 || sizeof(MSG_m09_comegetemptyglass_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 lookAtTarget;
} MSG_m09_waitforme_Payload;
typedef char check_msg_m09_waitforme_payload[(sizeof(void *) != 4 || sizeof(MSG_m09_waitforme_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 master;
} MSG_m10_masterarrived_Payload;
typedef char check_msg_m10_masterarrived_payload[(sizeof(void *) != 4 || sizeof(MSG_m10_masterarrived_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 car;
} MSG_m10_teleportintocar_Payload;
typedef char check_msg_m10_teleportintocar_payload[(sizeof(void *) != 4 || sizeof(MSG_m10_teleportintocar_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u32 geom;
} MSG_m12_attourpoint_Payload;
typedef char check_msg_m12_attourpoint_payload[(sizeof(void *) != 4 || sizeof(MSG_m12_attourpoint_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u32 object2;
} MSG_m12_bombexploded_Payload;
typedef char check_msg_m12_bombexploded_payload[(sizeof(void *) != 4 || sizeof(MSG_m12_bombexploded_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u32 mainHallRef;
    s32 destination2;
} MSG_m12_mainhall_Payload;
typedef char check_msg_m12_mainhall_payload[(sizeof(void *) != 4 || sizeof(MSG_m12_mainhall_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 pendingGuardRef;
    u8 alarmTalkState;
    u8 unknown5[3];
} MSG_m12_montrealarmtalk_Payload;
typedef char check_msg_m12_montrealarmtalk_payload[(sizeof(void *) != 4 || sizeof(MSG_m12_montrealarmtalk_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 sweepCommandData;
    u8 sweepLength;
    u8 startWaypoint;
    u8 unknown6[2];
} MSG_m12_sweepcommand_Payload;
typedef char check_msg_m12_sweepcommand_payload[(sizeof(void *) != 4 || sizeof(MSG_m12_sweepcommand_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 suitcaseItem;
} MSG_m12_takesuitcase_Payload;
typedef char check_msg_m12_takesuitcase_payload[(sizeof(void *) != 4 || sizeof(MSG_m12_takesuitcase_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 unknown0[4];
    s32 musicSound;
} MSG_msg_soundnotifystarted_Payload;
typedef char check_msg_msg_soundnotifystarted_payload[(sizeof(void *) != 4 || sizeof(MSG_msg_soundnotifystarted_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 sound;
} MSG_msg_soundnotifystopped_Payload;
typedef char check_msg_msg_soundnotifystopped_payload[(sizeof(void *) != 4 || sizeof(MSG_msg_soundnotifystopped_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 target3;
} MSG_nexttourpoint_Payload;
typedef char check_msg_nexttourpoint_payload[(sizeof(void *) != 4 || sizeof(MSG_nexttourpoint_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 selectedTrack;
} MSG_radiocontroller_switchchannel_Payload;
typedef char check_msg_radiocontroller_switchchannel_payload[(sizeof(void *) != 4 || sizeof(MSG_radiocontroller_switchchannel_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 revivingActor;
} MSG_revive_Payload;
typedef char check_msg_revive_payload[(sizeof(void *) != 4 || sizeof(MSG_revive_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 animId;
} MSG_scriptlnkubanimend_Payload;
typedef char check_msg_scriptlnkubanimend_payload[(sizeof(void *) != 4 || sizeof(MSG_scriptlnkubanimend_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 cameraRef;
    s32 subject;
    s32 flags;
    s32 extraFlags;
} MSG_securitycamera_objectvisible_Payload;
typedef char check_msg_securitycamera_objectvisible_payload[(sizeof(void *) != 4 || sizeof(MSG_securitycamera_objectvisible_Payload) == 0x10) ? 1 : -1];

typedef struct {
    s32 cameraRef;
    s32 subject;
    s32 flags;
    s32 extraFlags;
} MSG_securitycamera_objectvisibleupdate_Payload;
typedef char check_msg_securitycamera_objectvisibleupdate_payload[(sizeof(void *) != 4 || sizeof(MSG_securitycamera_objectvisibleupdate_Payload) == 0x10) ? 1 : -1];

typedef struct {
    s32 target;
    s32 dress;
} MSG_settarget_Payload;
typedef char check_msg_settarget_payload[(sizeof(void *) != 4 || sizeof(MSG_settarget_Payload) == 0x8) ? 1 : -1];

typedef struct {
    u8 stunGunFinished;
    u8 unknown1[3];
} MSG_stungunfinished_Payload;
typedef char check_msg_stungunfinished_payload[(sizeof(void *) != 4 || sizeof(MSG_stungunfinished_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 lightSwitch;
} MSG_togglelightswitchonenterroom_Payload;
typedef char check_msg_togglelightswitchonenterroom_payload[(sizeof(void *) != 4 || sizeof(MSG_togglelightswitchonenterroom_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 queuedChannel;
} MSG_tvcontroller_switchchannel_Payload;
typedef char check_msg_tvcontroller_switchchannel_payload[(sizeof(void *) != 4 || sizeof(MSG_tvcontroller_switchchannel_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 utilityBox;
} MSG_utilboxrepaired_Payload;
typedef char check_msg_utilboxrepaired_payload[(sizeof(void *) != 4 || sizeof(MSG_utilboxrepaired_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} MSG_walktoposcommand_Payload;
typedef char check_msg_walktoposcommand_payload[(sizeof(void *) != 4 || sizeof(MSG_walktoposcommand_Payload) == 0xc) ? 1 : -1];

typedef struct {
    s32 followTarget;
} MSG_walktorefcommand_Payload;
typedef char check_msg_walktorefcommand_payload[(sizeof(void *) != 4 || sizeof(MSG_walktorefcommand_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 eventCode;
} MSG_perception_Payload;
typedef char check_msg_perception_payload[(sizeof(void *) != 4 || sizeof(MSG_perception_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 unknown0[24];
    s32 hp;
    s32 damageSource;
    u8 unknown20[4];
    s32 hitResult;
    s32 damageType;
} MSG_actordamage_Payload;
typedef char check_msg_actordamage_payload[(sizeof(void *) != 4 || sizeof(MSG_actordamage_Payload) == 0x2c) ? 1 : -1];

typedef struct {
    s32 drinkSpot;
    s32 bartender;
} MSG_evm02_walktoparty_Payload;
typedef char check_msg_evm02_walktoparty_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_walktoparty_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 spot;
} MSG_evm02_party_idlestand_Payload;
typedef char check_msg_evm02_party_idlestand_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_party_idlestand_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 spot;
} MSG_evm02_party_idlesit_Payload;
typedef char check_msg_evm02_party_idlesit_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_party_idlesit_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 spot;
} MSG_evm02_party_idlesmoke_Payload;
typedef char check_msg_evm02_party_idlesmoke_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_party_idlesmoke_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 drinkSpot;
} MSG_evm02_party_toilet_Payload;
typedef char check_msg_evm02_party_toilet_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_party_toilet_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 drinkSpot;
    u8 pattedPartner;
    u8 unknown5[3];
} MSG_evm02_party_talk_Payload;
typedef char check_msg_evm02_party_talk_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_party_talk_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 drinkSpot;
} MSG_evm02_party_talkidle_Payload;
typedef char check_msg_evm02_party_talkidle_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_party_talkidle_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 drinkSpot;
} MSG_evm02_party_slapgirl_Payload;
typedef char check_msg_evm02_party_slapgirl_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_party_slapgirl_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyrosweepleft_Payload;
typedef char check_msg_ev_m11pyrosweepleft_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyrosweepleft_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyrosweepright_Payload;
typedef char check_msg_ev_m11pyrosweepright_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyrosweepright_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyrofireleft_Payload;
typedef char check_msg_ev_m11pyrofireleft_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyrofireleft_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyrofireright_Payload;
typedef char check_msg_ev_m11pyrofireright_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyrofireright_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyrobackburst_Payload;
typedef char check_msg_ev_m11pyrobackburst_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyrobackburst_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyrofrontburst_Payload;
typedef char check_msg_ev_m11pyrofrontburst_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyrofrontburst_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyroburnaround_Payload;
typedef char check_msg_ev_m11pyroburnaround_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyroburnaround_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyroraisehell_Payload;
typedef char check_msg_ev_m11pyroraisehell_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyroraisehell_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyrothegrandfinal_Payload;
typedef char check_msg_ev_m11pyrothegrandfinal_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyrothegrandfinal_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyroburstall_Payload;
typedef char check_msg_ev_m11pyroburstall_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyroburstall_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyrobursteven_Payload;
typedef char check_msg_ev_m11pyrobursteven_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyrobursteven_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyroburstodd_Payload;
typedef char check_msg_ev_m11pyroburstodd_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyroburstodd_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyromoses_Payload;
typedef char check_msg_ev_m11pyromoses_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyromoses_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 sideMode;
} MSG_ev_m11pyroinvmoses_Payload;
typedef char check_msg_ev_m11pyroinvmoses_payload[(sizeof(void *) != 4 || sizeof(MSG_ev_m11pyroinvmoses_Payload) == 0x4) ? 1 : -1];

typedef struct {
    s32 item;
    s32 carrier;
} MSG_m12_doxray_Payload;
typedef char check_msg_m12_doxray_payload[(sizeof(void *) != 4 || sizeof(MSG_m12_doxray_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 subject;
    s32 flags;
    s32 extraFlags;
} MSG_objectvisible_Payload;
typedef char check_msg_objectvisible_payload[(sizeof(void *) != 4 || sizeof(MSG_objectvisible_Payload) == 0xc) ? 1 : -1];

typedef struct {
    s32 subject;
    s32 flags;
    s32 extraFlags;
} MSG_objectvisibleupdate_Payload;
typedef char check_msg_objectvisibleupdate_payload[(sizeof(void *) != 4 || sizeof(MSG_objectvisibleupdate_Payload) == 0xc) ? 1 : -1];

typedef struct {
    s32 subject;
    s32 flags;
    s32 extraFlags;
} MSG_objectnotvisible_Payload;
typedef char check_msg_objectnotvisible_payload[(sizeof(void *) != 4 || sizeof(MSG_objectnotvisible_Payload) == 0xc) ? 1 : -1];

typedef struct {
    s32 waypoint;
    s32 event;
} MSG_waypointnotify_Payload;
typedef char check_msg_waypointnotify_payload[(sizeof(void *) != 4 || sizeof(MSG_waypointnotify_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 area;
    s32 object;
} MSG_checkinsideenter_Payload;
typedef char check_msg_checkinsideenter_payload[(sizeof(void *) != 4 || sizeof(MSG_checkinsideenter_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 area;
    s32 object;
} MSG_checkinsideleave_Payload;
typedef char check_msg_checkinsideleave_payload[(sizeof(void *) != 4 || sizeof(MSG_checkinsideleave_Payload) == 0x8) ? 1 : -1];

typedef struct {
    union {
        struct {
            u32 offerType;
            s32 weapon;
        };
        m2c_u64 rawTask;
    };
} MSG_gqcoffertask_Payload;
typedef char check_msg_gqcoffertask_payload[(sizeof(void *) != 4 || sizeof(MSG_gqcoffertask_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 actor;
    s32 item;
} MSG_itemwatch_Payload;
typedef char check_msg_itemwatch_payload[(sizeof(void *) != 4 || sizeof(MSG_itemwatch_Payload) == 0x8) ? 1 : -1];

typedef struct {
    s32 character;
} MSG_characterkilled_Payload;
typedef char check_msg_characterkilled_payload[(sizeof(void *) != 4 || sizeof(MSG_characterkilled_Payload) == 0x4) ? 1 : -1];

typedef struct {
    v3 position;
} MSG_updateposition_Payload;
typedef char check_msg_updateposition_payload[(sizeof(void *) != 4 || sizeof(MSG_updateposition_Payload) == 0xc) ? 1 : -1];

typedef struct {
    s32 camera;
} MSG_securitycamera_deactivate_Payload;
typedef char check_msg_securitycamera_deactivate_payload[(sizeof(void *) != 4 || sizeof(MSG_securitycamera_deactivate_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 unknown0[4];
    s32 waypoint;
    u8 unknown8[4];
    s32 duration;
} MSG_evm02_partydrink_Payload;
typedef char check_msg_evm02_partydrink_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_partydrink_Payload) == 0x10) ? 1 : -1];

typedef struct {
    s32 partner;
    s32 dialogueIndex;
} MSG_evm02_guesttalk_Payload;
typedef char check_msg_evm02_guesttalk_payload[(sizeof(void *) != 4 || sizeof(MSG_evm02_guesttalk_Payload) == 0x8) ? 1 : -1];

typedef struct {
    u8 runToStage;
} MSG_evm03_cometostage_Payload;
typedef char check_msg_evm03_cometostage_payload[(sizeof(void *) != 4 || sizeof(MSG_evm03_cometostage_Payload) == 0x1) ? 1 : -1];

typedef struct {
    s32 location;
} MSG_m06_politicianat_Payload;
typedef char check_msg_m06_politicianat_payload[(sizeof(void *) != 4 || sizeof(MSG_m06_politicianat_Payload) == 0x4) ? 1 : -1];

typedef struct {
    u8 chatFlagA;
    u8 unknown1[3];
    u8 chatFlagB;
} MSG_m09_chatcouple_Payload;
typedef char check_msg_m09_chatcouple_payload[(sizeof(void *) != 4 || sizeof(MSG_m09_chatcouple_Payload) == 0x5) ? 1 : -1];

#endif
