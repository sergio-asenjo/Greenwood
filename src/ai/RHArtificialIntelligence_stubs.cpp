#include "SBNullstr.h"
#include "RHArtificialIntelligence.h"

// TEMPLATE: GAME 0x004e5270 FOLDED
// ??0RHElementObjectListRoot@@QAE@ABV?$allocator@PAVRHElementObject@@@std@@@Z
RHElementObjectListRoot::RHElementObjectListRoot(const std::allocator<RHElementObject *> &source)
    : std::list<RHElementObject *>(source) {}

// FUNCTION: GAME 0x006091d0
SBGeoBoundingBox2D &SBGeoBoundingBox2D::FUN_006091d0(float scale)
{
    m_p0.m_x *= scale;
    m_p0.m_y *= scale;
    m_p1.m_x *= scale;
    m_p1.m_y *= scale;
    return *this;
}


// LIBRARY: GAME 0x00642a9f
// _time


bool RHArtificialIntelligenceActorCalls::Unk00470ce0() { return false; }
// FUNCTION: GAME 0x0041c130
std::string RHArtificialIntelligence::FUN_0041c130(int substate)
{
    switch (substate)
    {
    case 1: return
        // STRING: GAME 0x006aa13c
        "SUBSTATE-SLEEPING-FOREVER";
    case 2: return
        // STRING: GAME 0x006aa11c
        "SUBSTATE-SLEEPING-UNCONSCIOUS";
    case 3: return
        // STRING: GAME 0x006aa100
        "SUBSTATE-SLEEPING-NAPPING";
    case 4: return
        // STRING: GAME 0x006aa0e4
        "SUBSTATE-SLEEPING-AWAKENING";
    case 7: return
        // STRING: GAME 0x006aa0c8
        "SUBSTATE-DEFAULT-GOTOPOST";
    case 8: return
        // STRING: GAME 0x006aa0a8
        "SUBSTATE-DEFAULT-GOTOPOST-TURN";
    case 9: return
        // STRING: GAME 0x006aa08c
        "SUBSTATE-DEFAULT-GOTOROUTE";
    case 10: return
        // STRING: GAME 0x006aa06c
        "SUBSTATE-DEFAULT-GOTOROUTE-TURN";
    case 11: return
        // STRING: GAME 0x006aa054
        "SUBSTATE-DEFAULT-ONPOST";
    case 12: return
        // STRING: GAME 0x006aa028
        "SUBSTATE-DEFAULT-ONPOST-LOOKING-SIDEWARDS";
    case 13: return
        // STRING: GAME 0x006aa00c
        "SUBSTATE-DEFAULT-ENROUTE";
    case 14: return
        // STRING: GAME 0x006a9fec
        "SUBSTATE-DEFAULT-SCRIPT-DRIVEN";
    case 15: return
        // STRING: GAME 0x006a9fd0
        "SUBSTATE-DEFAULT-INMACRO";
    case 16: return
        // STRING: GAME 0x006a9fa4
        "SUBSTATE-DEFAULT-INMACRO-WAITING-FOR-DONE";
    case 17: return
        // STRING: GAME 0x006a9f80
        "SUBSTATE-DEFAULT-HOME-SWEET-HOME";
    case 18: return
        // STRING: GAME 0x006a9f54
        "SUBSTATE-DEFAULT-LOOKING-OFFICER-FOR-ADVICE";
    case 19: return
        // STRING: GAME 0x006a9f30
        "SUBSTATE-DEFAULT-LOOKING-FOR-CHARLY";
    case 20: return
        // STRING: GAME 0x006a9f00
        "SUBSTATE-DEFAULT-LOOKING-SIDEWARDS-FOR-CHARLY";
    case 21: return
        // STRING: GAME 0x006a9edc
        "SUBSTATE-DEFAULT-DETECTED-CHARLY";
    case 22: return
        // STRING: GAME 0x006a9ebc
        "SUBSTATE-DEFAULT-SYNCHRONIZING";
    case 23: return
        // STRING: GAME 0x006a9e9c
        "SUBSTATE-DEFAULT-PATROL-ENROUTE";
    case 24: return
        // STRING: GAME 0x006a9e74
        "SUBSTATE-DEFAULT-PATROL-ENROUTE-WAITING";
    case 25: return
        // STRING: GAME 0x006a9e54
        "SUBSTATE-DEFAULT-LOOKING-SHADOW";
    case 26: return
        // STRING: GAME 0x006a9e28
        "SUBSTATE-DEFAULT-CHILD-APPROACHED-WHISTLING";
    case 29: return
        // STRING: GAME 0x006a9e0c
        "SUBSTATE-WONDERING-WATCHING";
    case 30: return
        // STRING: GAME 0x006a9dec
        "SUBSTATE-WONDERING-LOOKING-1";
    case 31: return
        // STRING: GAME 0x006a9dc4
        "SUBSTATE-WONDERING-LOOKING-1-SIDEWARDS";
    case 32: return
        // STRING: GAME 0x006a9da4
        "SUBSTATE-WONDERING-LOOKING-2";
    case 33: return
        // STRING: GAME 0x006a9d7c
        "SUBSTATE-WONDERING-LOOKING-2-SIDEWARDS";
    case 34: return
        // STRING: GAME 0x006a9d5c
        "SUBSTATE-WONDERING-LOOKING-3";
    case 35: return
        // STRING: GAME 0x006a9d34
        "SUBSTATE-WONDERING-LOOKING-3-SIDEWARDS";
    case 36: return
        // STRING: GAME 0x006a9d10
        "SUBSTATE-WONDERING-WASP-IN-ARMOUR";
    case 37: return
        // STRING: GAME 0x006a9ce8
        "SUBSTATE-WONDERING-APPLE-REACTIONTIME";
    case 38: return
        // STRING: GAME 0x006a9cc0
        "SUBSTATE-WONDERING-APPLE-CHASING-CHILD";
    case 39: return
        // STRING: GAME 0x006a9c90
        "SUBSTATE-WONDERING-APPLE-CHASING-CHILD-WAITING";
    case 40: return
        // STRING: GAME 0x006a9c64
        "SUBSTATE-WONDERING-APPLE-CHASING-CHILD-END";
    case 41: return
        // STRING: GAME 0x006a9c3c
        "SUBSTATE-WONDERING-MONEY-REACTIONTIME";
    case 42: return
        // STRING: GAME 0x006a9c14
        "SUBSTATE-WONDERING-APPROACHING-MONEY";
    case 43: return
        // STRING: GAME 0x006a9bec
        "SUBSTATE-WONDERING-RUNNING-FOR-MONEY";
    case 44: return
        // STRING: GAME 0x006a9bcc
        "SUBSTATE-WONDERING-TAKING-MONEY";
    case 45: return
        // STRING: GAME 0x006a9ba4
        "SUBSTATE-WONDERING-BRAWL-REACTIONTIME";
    case 46: return
        // STRING: GAME 0x006a9b7c
        "SUBSTATE-WONDERING-BRAWL-APPROACHING";
    case 47: return
        // STRING: GAME 0x006a9b58
        "SUBSTATE-WONDERING-BRAWL-HITTING";
    case 48: return
        // STRING: GAME 0x006a9b38
        "SUBSTATE-WONDERING-BRAWL-GOTHIT";
    case 49: return
        // STRING: GAME 0x006a9b14
        "SUBSTATE-WONDERING-BRAWL-RECOVERING";
    case 50: return
        // STRING: GAME 0x006a9ae8
        "SUBSTATE-WONDERING-WATCHING-FOR-MORE-MONEY";
    case 51: return
        // STRING: GAME 0x006a9ac0
        "SUBSTATE-WONDERING-APPROACHING-TO-LOOT";
    case 52: return
        // STRING: GAME 0x006a9aa4
        "SUBSTATE-WONDERING-LOOTING";
    case 53: return
        // STRING: GAME 0x006a9a80
        "SUBSTATE-WONDERING-ALE-REACTIONTIME";
    case 54: return
        // STRING: GAME 0x006a9a5c
        "SUBSTATE-WONDERING-APPROACHING-ALE";
    case 55: return
        // STRING: GAME 0x006a9a3c
        "SUBSTATE-WONDERING-DRINKING-ALE";
    case 56: return
        // STRING: GAME 0x006a9a20
        "SUBSTATE-WONDERING-ALE-AWAY";
    case 57: return
        // STRING: GAME 0x006a99f8
        "SUBSTATE-WONDERING-WATCHING-TOWER-GUARD";
    case 58: return
        // STRING: GAME 0x006a99d8
        "SUBSTATE-WONDERING-UNDER-NET";
    case 59: return
        // STRING: GAME 0x006a99ac
        "SUBSTATE-WONDERING-CIVILIAN-ADMIRING-HERO";
    case 60: return
        // STRING: GAME 0x006a997c
        "SUBSTATE-WONDERING-CIVILIAN-ENEMY-REACTIONTIME";
    case 61: return
        // STRING: GAME 0x006a994c
        "SUBSTATE-WONDERING-CIVILIAN-BODY-REACTIONTIME";
    case 62: return
        // STRING: GAME 0x006a9924
        "SUBSTATE-WONDERING-OFFICER-SEEING-BRAWL";
    case 63: return
        // STRING: GAME 0x006a98f4
        "SUBSTATE-WONDERING-OFFICER-APPROACHING-BRAWL";
    case 64: return
        // STRING: GAME 0x006a98c8
        "SUBSTATE-WONDERING-OFFICER-FINISHING-BRAWL";
    case 65: return
        // STRING: GAME 0x006a9888
        "SUBSTATE-WONDERING-SOLDIER-LOOKING-OFFICER-WHO-FINISHED-BRAWL";
    case 66: return
        // STRING: GAME 0x006a9864
        "SUBSTATE-WONDERING-HEARD-WHISTLING";
    case 67: return
        // STRING: GAME 0x006a983c
        "SUBSTATE-WONDERING-WATCHING-WHISTLING";
    case 68: return
        // STRING: GAME 0x006a980c
        "SUBSTATE-WONDERING-CHILD-APPROACHING-WHISTLING";
    case 71: return
        // STRING: GAME 0x006a97e0
        "SUBSTATE-SEEKING-HEARDSTEPS-REACTIONTIME";
    case 72: return
        // STRING: GAME 0x006a97c4
        "SUBSTATE-SEEKING-HEARDSTEPS";
    case 73: return
        // STRING: GAME 0x006a97a8
        "SUBSTATE-SEEKING-SEEKPOINT";
    case 74: return
        // STRING: GAME 0x006a9784
        "SUBSTATE-SEEKING-SEEKPOINT-WATCHING";
    case 75: return
        // STRING: GAME 0x006a9754
        "SUBSTATE-SEEKING-SEEKPOINT-WATCHING-SIDEWARDS";
    case 76: return
        // STRING: GAME 0x006a9720
        "SUBSTATE-SEEKING-SEEKPOINT-PASSED-AMBUSH-POINT-LEFT";
    case 77: return
        // STRING: GAME 0x006a96e8
        "SUBSTATE-SEEKING-SEEKPOINT-PASSED-AMBUSH-POINT-RIGHT";
    case 78: return
        // STRING: GAME 0x006a96b4
        "SUBSTATE-SEEKING-SEEKPOINT-CHECKING-AMBUSH-POINT";
    case 79: return
        // STRING: GAME 0x006a9684
        "SUBSTATE-SEEKING-SEEKPOINT-APPROACHING-BEGGAR";
    case 80: return
        // STRING: GAME 0x006a9654
        "SUBSTATE-SEEKING-SEEKPOINT-IDENTIFYING-BEGGAR-1";
    case 81: return
        // STRING: GAME 0x006a9624
        "SUBSTATE-SEEKING-SEEKPOINT-IDENTIFYING-BEGGAR-2";
    case 82: return
        // STRING: GAME 0x006a9604
        "SUBSTATE-SEEKING-JUST-WATCHING";
    case 83: return
        // STRING: GAME 0x006a95d8
        "SUBSTATE-SEEKING-JUST-WATCHING-SIDEWARDS";
    case 84: return
        // STRING: GAME 0x006a95a8
        "SUBSTATE-SEEKING-KNIGHT-WATCHING-TOWER-GUARD";
    case 85: return
        // STRING: GAME 0x006a9580
        "SUBSTATE-SEEKING-OFFICER-CALL-SOLDIER";
    case 86: return
        // STRING: GAME 0x006a9554
        "SUBSTATE-SEEKING-OFFICER-WAIT-FOR-SOLDIER";
    case 87: return
        // STRING: GAME 0x006a9528
        "SUBSTATE-SEEKING-OFFICER-INSTRUCT-SOLDIER";
    case 88: return
        // STRING: GAME 0x006a94f0
        "SUBSTATE-SEEKING-OFFICER-WAIT-FOR-INSTRUCTED-SOLDIER";
    case 89: return
        // STRING: GAME 0x006a94bc
        "SUBSTATE-SEEKING-OFFICER-GET-REPORT-FROM-SOLDIER";
    case 90: return
        // STRING: GAME 0x006a9480
        "SUBSTATE-SEEKING-OFFICER-GET-ALERTING-REPORT-FROM-SOLDIER";
    case 91: return
        // STRING: GAME 0x006a9454
        "SUBSTATE-SEEKING-SOLDIER-CALLED-BY-OFFICER";
    case 92: return
        // STRING: GAME 0x006a942c
        "SUBSTATE-SEEKING-SOLDIER-GO-TO-OFFICER";
    case 93: return
        // STRING: GAME 0x006a93f8
        "SUBSTATE-SEEKING-SOLDIER-GET-INSTRUCTED-BY-OFFICER";
    case 94: return
        // STRING: GAME 0x006a93cc
        "SUBSTATE-SEEKING-SOLDIER-RETURN-TO-OFFICER";
    case 95: return
        // STRING: GAME 0x006a939c
        "SUBSTATE-SEEKING-SOLDIER-GIVE-REPORT-TO-OFFICER";
    case 96: return
        // STRING: GAME 0x006a935c
        "SUBSTATE-SEEKING-SOLDIER-GIVE-ALERTING-REPORT-TO-OFFICER-START";
    case 97: return
        // STRING: GAME 0x006a931c
        "SUBSTATE-SEEKING-SOLDIER-GIVE-ALERTING-REPORT-TO-OFFICER-POINT";
    case 98: return
        // STRING: GAME 0x006a92dc
        "SUBSTATE-SEEKING-SOLDIER-GIVE-ALERTING-REPORT-TO-OFFICER-END";
    case 99: return
        // STRING: GAME 0x006a92b8
        "SUBSTATE-SEEKING-OFFICER-CALL-GROUP";
    case 100: return
        // STRING: GAME 0x006a9290
        "SUBSTATE-SEEKING-OFFICER-WAIT-FOR-GROUP";
    case 101: return
        // STRING: GAME 0x006a9250
        "SUBSTATE-SEEKING-OFFICER-WAIT-INSIDE-HOUSE-TO-INSTRUCT-GROUP";
    case 102: return
        // STRING: GAME 0x006a9214
        "SUBSTATE-SEEKING-OFFICER-LEAVING-HOUSE-TO-INSTRUCT-GROUP";
    case 103: return
        // STRING: GAME 0x006a91ec
        "SUBSTATE-SEEKING-OFFICER-INSTRUCT-GROUP";
    case 104: return
        // STRING: GAME 0x006a91b8
        "SUBSTATE-SEEKING-OFFICER-INSTRUCT-GROUP-POINTING";
    case 105: return
        // STRING: GAME 0x006a9184
        "SUBSTATE-SEEKING-OFFICER-WAIT-FOR-INSTRUCTED-GROUP";
    case 106: return
        // STRING: GAME 0x006a9158
        "SUBSTATE-SEEKING-GROUP-CALLED-BY-OFFICER";
    case 107: return
        // STRING: GAME 0x006a9130
        "SUBSTATE-SEEKING-GROUP-GO-TO-OFFICER";
    case 108: return
        // STRING: GAME 0x006a90fc
        "SUBSTATE-SEEKING-GROUP-GET-INSTRUCTED-BY-OFFICER";
    case 109: return
        // STRING: GAME 0x006a90d8
        "SUBSTATE-SEEKING-BODY-REACTIONTIME";
    case 110: return
        // STRING: GAME 0x006a90c0
        "SUBSTATE-SEEKING-BODY";
    case 111: return
        // STRING: GAME 0x006a90a8
        "SUBSTATE-SEEKING-NET";
    case 112: return
        // STRING: GAME 0x006a908c
        "SUBSTATE-SEEKING-TAKING-NET";
    case 113: return
        // STRING: GAME 0x006a9064
        "SUBSTATE-SEEKING-BODY-LOOKING-DEAD-BODY";
    case 114: return
        // STRING: GAME 0x006a903c
        "SUBSTATE-SEEKING-BODY-AWAKENING-SLEEPER";
    case 115: return
        // STRING: GAME 0x006a900c
        "SUBSTATE-SEEKING-OFFICER-LOOKING-FOR-SOLDIERS-1";
    case 116: return
        // STRING: GAME 0x006a8fd0
        "SUBSTATE-SEEKING-OFFICER-LOOKING-FOR-SOLDIERS-1-SIDEWARDS";
    case 117: return
        // STRING: GAME 0x006a8fa0
        "SUBSTATE-SEEKING-OFFICER-LOOKING-FOR-SOLDIERS-2";
    case 118: return
        // STRING: GAME 0x006a8f64
        "SUBSTATE-SEEKING-OFFICER-LOOKING-FOR-SOLDIERS-2-SIDEWARDS";
    case 119: return
        // STRING: GAME 0x006a8f34
        "SUBSTATE-SEEKING-OFFICER-LOOKING-FOR-SOLDIERS-3";
    case 120: return
        // STRING: GAME 0x006a8ef8
        "SUBSTATE-SEEKING-OFFICER-LOOKING-FOR-SOLDIERS-3-SIDEWARDS";
    case 121: return
        // STRING: GAME 0x006a8ed4
        "SUBSTATE-SEEKING-RUNNING-TO-OFFICER";
    case 122: return
        // STRING: GAME 0x006a8ea8
        "SUBSTATE-SEEKING-RUNNING-TO-OFFICER-SEEN";
    case 123: return
        // STRING: GAME 0x006a8e74
        "SUBSTATE-SEEKING-OFFICER-WAIT-FOR-ALERTING-SOLDIER";
    case 124: return
        // STRING: GAME 0x006a8e50
        "SUBSTATE-SEEKING-ARROW-REACTIONTIME";
    case 125: return
        // STRING: GAME 0x006a8e38
        "SUBSTATE-SEEKING-ARROW";
    case 126: return
        // STRING: GAME 0x006a8e10
        "SUBSTATE-SEEKING-ARROW-JUST-WATCHING";
    case 127: return
        // STRING: GAME 0x006a8de0
        "SUBSTATE-SEEKING-ARROW-JUST-WATCHING-SIDEWARDS";
    case 128: return
        // STRING: GAME 0x006a8dc8
        "SUBSTATE-SEEKING-CHARLY";
    case 129: return
        // STRING: GAME 0x006a8da4
        "SUBSTATE-SEEKING-CHARLY-WATCHING";
    case 130: return
        // STRING: GAME 0x006a8d80
        "SUBSTATE-SEEKING-DETECTED-CHARLY";
    case 131: return
        // STRING: GAME 0x006a8d58
        "SUBSTATE-SEEKING-SEND-CHARLY-TO-OFFICER";
    case 132: return
        // STRING: GAME 0x006a8d2c
        "SUBSTATE-SEEKING-LOOKING-RESURRECTED-CHARLY";
    case 133: return
        // STRING: GAME 0x006a8d04
        "SUBSTATE-SEEKING-CHARLY-SENT-TO-OFFICER";
    case 134: return
        // STRING: GAME 0x006a8cdc
        "SUBSTATE-SEEKING-CHARLY-GO-TO-OFFICER";
    case 135: return
        // STRING: GAME 0x006a8cb0
        "SUBSTATE-SEEKING-CHARLY-GO-TO-OFFICER-SEEN";
    case 136: return
        // STRING: GAME 0x006a8c80
        "SUBSTATE-SEEKING-CHARLY-GET-LECTURE-BY-OFFICER";
    case 137: return
        // STRING: GAME 0x006a8c54
        "SUBSTATE-SEEKING-OFFICER-WAIT-FOR-CHARLY";
    case 138: return
        // STRING: GAME 0x006a8c2c
        "SUBSTATE-SEEKING-OFFICER-LECTURE-CHARLY";
    case 139: return
        // STRING: GAME 0x006a8bf8
        "SUBSTATE-SEEKING-OFFICER-LECTURE-CHARLY-POINTING";
    case 140: return
        // STRING: GAME 0x006a8bcc
        "SUBSTATE-SEEKING-COMBAT-ALERT-REACTIONTIME";
    case 141: return
        // STRING: GAME 0x006a8bac
        "SUBSTATE-SEEKING-COMBAT-ALERT";
    case 142: return
        // STRING: GAME 0x006a8b7c
        "SUBSTATE-SEEKING-CIVILIAN-RUNNING-TO-SOLDIER";
    case 143: return
        // STRING: GAME 0x006a8b48
        "SUBSTATE-SEEKING-CIVILIAN-RUNNING-TO-SOLDIER-SEEN";
    case 144: return
        // STRING: GAME 0x006a8b08
        "SUBSTATE-SEEKING-CIVILIAN-GIVE-ALERTING-REPORT-TO-SOLDIER-START";
    case 145: return
        // STRING: GAME 0x006a8ac8
        "SUBSTATE-SEEKING-CIVILIAN-GIVE-ALERTING-REPORT-TO-SOLDIER-POINT";
    case 146: return
        // STRING: GAME 0x006a8a88
        "SUBSTATE-SEEKING-CIVILIAN-GIVE-ALERTING-REPORT-TO-SOLDIER-END";
    case 147: return
        // STRING: GAME 0x006a8a5c
        "SUBSTATE-SEEKING-WAIT-FOR-ALERTING-CIVILIAN";
    case 148: return
        // STRING: GAME 0x006a8a30
        "SUBSTATE-SEEKING-GET-REPORT-FROM-CIVILIAN";
    case 149: return
        // STRING: GAME 0x006a89fc
        "SUBSTATE-SEEKING-GET-ALERTING-REPORT-FROM-CIVILIAN";
    case 152: return
        // STRING: GAME 0x006a89d4
        "SUBSTATE-ATTACKING-REACTIONTIME-TURNING";
    case 153: return
        // STRING: GAME 0x006a89b4
        "SUBSTATE-ATTACKING-REACTIONTIME";
    case 154: return
        // STRING: GAME 0x006a898c
        "SUBSTATE-ATTACKING-REACTIONTIME-RUNNING";
    case 155: return
        // STRING: GAME 0x006a8968
        "SUBSTATE-ATTACKING-RUNNING-TO-ENEMY";
    case 156: return
        // STRING: GAME 0x006a8944
        "SUBSTATE-ATTACKING-WALKING-TO-ENEMY";
    case 157: return
        // STRING: GAME 0x006a8920
        "SUBSTATE-ATTACKING-CHARGING-ENEMY";
    case 158: return
        // STRING: GAME 0x006a88f8
        "SUBSTATE-ATTACKING-OVERVIEW-LOOK-LEFT";
    case 159: return
        // STRING: GAME 0x006a88d0
        "SUBSTATE-ATTACKING-OVERVIEW-LOOK-RIGHT";
    case 160: return
        // STRING: GAME 0x006a88b0
        "SUBSTATE-ATTACKING-SWORDFIGHT";
    case 161: return
        // STRING: GAME 0x006a8880
        "SUBSTATE-ATTACKING-SWORDFIGHT-SPECIAL-STRIKE";
    case 162: return
        // STRING: GAME 0x006a8858
        "SUBSTATE-ATTACKING-SWORDFIGHT-PARADE";
    case 163: return
        // STRING: GAME 0x006a8830
        "SUBSTATE-ATTACKING-QUITTING-SWORDFIGHT";
    case 164: return
        // STRING: GAME 0x006a8814
        "SUBSTATE-ATTACKING-RESERVE";
    case 165: return
        // STRING: GAME 0x006a87f0
        "SUBSTATE-ATTACKING-RESERVE-OVERVIEW";
    case 166: return
        // STRING: GAME 0x006a87c8
        "SUBSTATE-ATTACKING-APPROACH-TO-OBSERVE";
    case 167: return
        // STRING: GAME 0x006a87ac
        "SUBSTATE-ATTACKING-OBSERVE";
    case 168: return
        // STRING: GAME 0x006a8788
        "SUBSTATE-ATTACKING-OBSERVE-AND-MOVE";
    case 169: return
        // STRING: GAME 0x006a876c
        "SUBSTATE-ATTACKING-GOT-HIT";
    case 170: return
        // STRING: GAME 0x006a8744
        "SUBSTATE-ATTACKING-GOT-HIT-STANDING-UP";
    case 171: return
        // STRING: GAME 0x006a8728
        "SUBSTATE-ATTACKING-HITTING";
    case 172: return
        // STRING: GAME 0x006a86fc
        "SUBSTATE-ATTACKING-APPROACHING-NEW-ENEMY";
    case 173: return
        // STRING: GAME 0x006a86d0
        "SUBSTATE-ATTACKING-MOVING-AROUND-OLD-ENEMY";
    case 174: return
        // STRING: GAME 0x006a86a0
        "SUBSTATE-ATTACKING-APPROACHING-SLEEPING-ENEMY";
    case 175: return
        // STRING: GAME 0x006a8674
        "SUBSTATE-ATTACKING-KILLING-SLEEPING-ENEMY";
    case 176: return
        // STRING: GAME 0x006a8654
        "SUBSTATE-ATTACKING-BOW-SHOOTING";
    case 177: return
        // STRING: GAME 0x006a8634
        "SUBSTATE-ATTACKING-BOW-LOADING";
    case 178: return
        // STRING: GAME 0x006a8614
        "SUBSTATE-ATTACKING-BOW-AIMING";
    case 179: return
        // STRING: GAME 0x006a85f0
        "SUBSTATE-ATTACKING-BOW-OBSERVING";
    case 180: return
        // STRING: GAME 0x006a85c4
        "SUBSTATE-ATTACKING-BOW-OBSERVING-LOADING";
    case 181: return
        // STRING: GAME 0x006a8594
        "SUBSTATE-ATTACKING-ARCHER-RETIRE-FROM-COMBAT";
    case 182: return
        // STRING: GAME 0x006a8560
        "SUBSTATE-ATTACKING-ARCHER-RETIRE-FROM-COMBAT-TURN";
    case 183: return
        // STRING: GAME 0x006a8534
        "SUBSTATE-ATTACKING-PROTECTING-WITH-SHIELD";
    case 184: return
        // STRING: GAME 0x006a8508
        "SUBSTATE-ATTACKING-ADVANCING-WITH-SHIELD";
    case 185: return
        // STRING: GAME 0x006a84d4
        "SUBSTATE-ATTACKING-BOW-RUNNING-BEHIND-SHIELD-BEARER";
    case 186: return
        // STRING: GAME 0x006a84a8
        "SUBSTATE-ATTACKING-BOW-CORRECTING-POSITION";
    case 187: return
        // STRING: GAME 0x006a848c
        "SUBSTATE-ATTACKING-PHALANX";
    case 188: return
        // STRING: GAME 0x006a8464
        "SUBSTATE-ATTACKING-RUNNING-TO-PHALANX";
    case 189: return
        // STRING: GAME 0x006a8438
        "SUBSTATE-ATTACKING-OFFICER-GIVING-ORDERS";
    case 190: return
        // STRING: GAME 0x006a8404
        "SUBSTATE-ATTACKING-OFFICER-GIVING-ORDERS-WAITING";
    case 191: return
        // STRING: GAME 0x006a83dc
        "SUBSTATE-ATTACKING-TOO-PROUD-TO-ATTACK";
    case 192: return
        // STRING: GAME 0x006a83ac
        "SUBSTATE-ATTACKING-TOO-PROUD-TO-ATTACK-OVERVIEW";
    case 193: return
        // STRING: GAME 0x006a837c
        "SUBSTATE-ATTACKING-TOO-PROUD-TO-ATTACK-RETIRE";
    case 194: return
        // STRING: GAME 0x006a8348
        "SUBSTATE-ATTACKING-TOO-PROUD-TO-ATTACK-RETIRE-TURN";
    case 195: return
        // STRING: GAME 0x006a8318
        "SUBSTATE-ATTACKING-TOO-PROUD-TO-ATTACK-APPROACH";
    case 196: return
        // STRING: GAME 0x006a82f0
        "SUBSTATE-ATTACKING-TOWER-GUARD-ALERT";
    case 197: return
        // STRING: GAME 0x006a82c8
        "SUBSTATE-ATTACKING-TOWER-GUARD-OBSERVE";
    case 198: return
        // STRING: GAME 0x006a8298
        "SUBSTATE-ATTACKING-ARCHER-RUN-ON-SHOOTING-PATH";
    case 199: return
        // STRING: GAME 0x006a825c
        "SUBSTATE-ATTACKING-ARCHER-RUN-ON-SHOOTING-PATH-FINAL-SPRINT";
    case 200: return
        // STRING: GAME 0x006a8228
        "SUBSTATE-ATTACKING-ARCHER-RUN-ON-SHOOTING-PATH-TURN";
    case 201: return
        // STRING: GAME 0x006a81f8
        "SUBSTATE-ATTACKING-ARCHER-WAIT-ON-ACHERY-PATH";
    case 202: return
        // STRING: GAME 0x006a81c0
        "SUBSTATE-ATTACKING-ARCHER-WAIT-ON-ACHERY-PATH-BENDING";
    case 203: return
        // STRING: GAME 0x006a819c
        "SUBSTATE-ATTACKING-DOOR-FIGHT-DELAY";
    case 204: return
        // STRING: GAME 0x006a8174
        "SUBSTATE-ATTACKING-DOOR-FIGHT-LEAVING";
    case 205: return
        // STRING: GAME 0x006a814c
        "SUBSTATE-ATTACKING-DOOR-FIGHT-TURNING";
    case 206: return
        // STRING: GAME 0x006a8124
        "SUBSTATE-ATTACKING-DOOR-FIGHT-WAITING";
    case 207: return
        // STRING: GAME 0x006a80ec
        "SUBSTATE-ATTACKING-RIDER-CHARGING-APPROACHING-BLINDLY";
    case 208: return
        // STRING: GAME 0x006a80bc
        "SUBSTATE-ATTACKING-RIDER-CHARGING-APPROACHING";
    case 209: return
        // STRING: GAME 0x006a8090
        "SUBSTATE-ATTACKING-RIDER-CHARGING-PASSING";
    case 210: return
        // STRING: GAME 0x006a805c
        "SUBSTATE-ATTACKING-RIDER-CHARGING-GETTING-DISTANCE";
    case 211: return
        // STRING: GAME 0x006a8030
        "SUBSTATE-ATTACKING-RIDER-CHARGING-RETURNING";
    case 212: return
        // STRING: GAME 0x006a8008
        "SUBSTATE-ATTACKING-REACTIONTIME-BENDING";
    case 213: return
        // STRING: GAME 0x006a7fd8
        "SUBSTATE-ATTACKING-ARCHER-WAIT-ON-BEND-POINT";
    case 214: return
        // STRING: GAME 0x006a7fb4
        "SUBSTATE-ATTACKING-DUMMY-BEHAVIOUR";
    case 217: return
        // STRING: GAME 0x006a7f94
        "SUBSTATE-MENACING-PC-IN-COMA";
    case 220: return
        // STRING: GAME 0x006a7f74
        "SUBSTATE-FLEEING-RUN-TO-HIDE";
    case 221: return
        // STRING: GAME 0x006a7f54
        "SUBSTATE-FLEEING-RUN-TO-DOOR";
    case 222: return
        // STRING: GAME 0x006a7f3c
        "SUBSTATE-FLEEING-HIDING";
    case 223: return
        // STRING: GAME 0x006a7f14
        "SUBSTATE-FLEEING-RUN-FOR-ARROW-RESERVES";
    case 224: return
        // STRING: GAME 0x006a7efc
        "SUBSTATE-FLEEING-PANIC";
    case 225: return
        // STRING: GAME 0x006a7edc
        "SUBSTATE-FLEEING-CHILD-CHASED";
    case 226: return
        // STRING: GAME 0x006a7eac
        "SUBSTATE-FLEEING-CHILD-CHASED-SUPPLEMENTAL-RUNS";
    case 227: return
        // STRING: GAME 0x006a7e88
        "SUBSTATE-FLEEING-CHILD-CHASED-END";
    case 228: return
        // STRING: GAME 0x006a7e60
        "SUBSTATE-FLEEING-CHILD-FRIEND-CHASED";
    case 229: return
        // STRING: GAME 0x006a7e38
        "SUBSTATE-FLEEING-RUN-TO-ALERT-SOLDIERS";
    case 230: return
        // STRING: GAME 0x006a7e14
        "SUBSTATE-FLEEING-RETIRE-FROM-COMBAT";
    case 231: return
        // STRING: GAME 0x006a7de8
        "SUBSTATE-FLEEING-RETIRE-FROM-COMBAT-TURN";
    case 232: return
        // STRING: GAME 0x006a7dbc
        "SUBSTATE-FLEEING-MERRY-MAN-RUN-TO-LEAVE-MAP";
    case 233: return
        // STRING: GAME 0x006a7d94
        "SUBSTATE-FLEEING-MERRY-MAN-LEAVE-MAP";
    case 236: return
        // STRING: GAME 0x006a7d6c
        "SUBSTATE-ATTACKING-SWORDFIGHT-STEP-BACK";
    case 237: return
        // STRING: GAME 0x006a7d40
        "SUBSTATE-WONDERING-APPLE-SAUCE-IN-THE-VISOR";
    case 238: return
        // STRING: GAME 0x006a7d18
        "SUBSTATE-DEFAULT-PATROL-ENROUTE-RUNNING";
    case 239: return
        // STRING: GAME 0x006a7cfc
        "SUBSTATE-DEFAULT-GOTOCHIEF";
    case 240: return
        // STRING: GAME 0x006a7ccc
        "SUBSTATE-DEFAULT-PATROL-CHIEF-RETURN-TO-PATROL";
    case 241: return
        // STRING: GAME 0x006a7ca0
        "SUBSTATE-WONDERING-APPROACHING-BRAWL-VICTIM";
    case 242: return
        // STRING: GAME 0x006a7c78
        "SUBSTATE-WONDERING-AWAKEN-BRAWL-VICTIM";
    case 243: return
        // STRING: GAME 0x006a7c44
        "SUBSTATE-WONDERING-OFFICER-FINISHING-BRAWL-WAITING";
    case 244: return
        // STRING: GAME 0x006a7c0c
        "SUBSTATE-ATTACKING-RETURN-TO-OTHER-PC-AFTER-MENACING";
    case 245: return
        // STRING: GAME 0x006a7bd8
        "SUBSTATE-SEEKING-CHARLY-GET-LECTURE-BY-OFFICER-2";
    case 246: return
        // STRING: GAME 0x006a7bb0
        "SUBSTATE-ATTACKING-RUNNING-TO-LADDER";
    case 247: return
        // STRING: GAME 0x006a7b88
        "SUBSTATE-ATTACKING-WAITING-AT-LADDER";
    case 248: return
        // STRING: GAME 0x006a7b58
        "SUBSTATE-SEEKING-HEARDSTEPS-PRE-REACTIONTIME";
    case 249: return
        // STRING: GAME 0x006a7b38
        "SUBSTATE-ATTACKING-LAST-RESERVE";
    case 252: return
        // STRING: GAME 0x006a7b18
        "SUBSTATE-SEEKING-GOT-STOP-EVENT";
    case 253: return
        // STRING: GAME 0x006a7ae0
        "SUBSTATE-SEEKING-GET-ALERTING-REPORT-FROM-CIVILIAN-LOOK";
    default: return
        // STRING: GAME 0x006a7ad0
        "SUBSTATE-???";
    }
}

// FUNCTION: GAME 0x0041f540
std::string RHArtificialIntelligence::FUN_0041f540(int stimulus)
{
    switch (stimulus)
    {
    case 0: return
        // STRING: GAME 0x006aa694
        "EVENT-VIEW";
    case 1: return
        // STRING: GAME 0x006aa684
        "EVENT-OUTOFVIEW";
    case 2: return
        // STRING: GAME 0x006aa678
        "EVENT-HEAR";
    case 3: return
        // STRING: GAME 0x006aa664
        "EVENT-REACHPOINT";
    case 4: return
        // STRING: GAME 0x006aa648
        "EVENT-COULDNT-REACHPOINT";
    case 5: return
        // STRING: GAME 0x006aa63c
        "EVENT-DONE";
    case 6: return
        // STRING: GAME 0x006aa628
        "EVENT-IMPOSSIBLE";
    case 7: return
        // STRING: GAME 0x006aa61c
        "EVENT-TIMER";
    case 8: return
        // STRING: GAME 0x006aa608
        "EVENT-PC-SHOT-AT-ME";
    case 9: return
        // STRING: GAME 0x006aa5f8
        "EVENT-SEESBODY";
    case 10: return
        // STRING: GAME 0x006aa5e4
        "EVENT-SEESOBJECT";
    case 11: return
        // STRING: GAME 0x006aa5d0
        "EVENT-SEES-SOLDIER";
    case 12: return
        // STRING: GAME 0x006aa5b4
        "EVENT-SEESFRIENDINTROUBLE";
    case 13: return
        // STRING: GAME 0x006aa5a4
        "EVENT-FITAGAIN";
    case 14: return
        // STRING: GAME 0x006aa594
        "EVENT-GOTHIT";
    case 15: return
        // STRING: GAME 0x006aa578
        "EVENT-LOSE-CONSCIOUSNESS";
    case 16: return
        // STRING: GAME 0x006aa564
        "EVENT-MISSES-CHARLY";
    case 17: return
        // STRING: GAME 0x006aa550
        "EVENT-OBJECT-AWAY";
    case 18: return
        // STRING: GAME 0x006aa53c
        "EVENT-SEES-CHARLY";
    case 19: return
        // STRING: GAME 0x006aa528
        "EVENT-SYNC-CHARLY";
    case 20: return
        // STRING: GAME 0x006aa50c
        "EVENT-AFTER-SCRIPT-GO-ON";
    case 21: return
        // STRING: GAME 0x006aa4f4
        "EVENT-RETURN-TO-DUTY";
    case 22: return
        // STRING: GAME 0x006aa4e8
        "EVENT-PANIC";
    case 23: return
        // STRING: GAME 0x006aa4d0
        "EVENT-ENTER-SWORDFIGHT";
    case 24: return
        // STRING: GAME 0x006aa4b8
        "EVENT-QUIT-SWORDFIGHT";
    case 25: return
        // STRING: GAME 0x006aa4a4
        "EVENT-SWORDSTRIKE";
    case 26: return
        // STRING: GAME 0x006aa498
        "EVENT-WASP";
    case 27: return
        // STRING: GAME 0x006aa488
        "EVENT-WASP-AWAY";
    case 28: return
        // STRING: GAME 0x006aa47c
        "EVENT-APPLE";
    case 29: return
        // STRING: GAME 0x006aa470
        "EVENT-NET";
    case 30: return
        // STRING: GAME 0x006aa460
        "EVENT-NET-AWAY";
    case 31: return
        // STRING: GAME 0x006aa44c
        "EVENT-SEES-BEGGAR";
    case 32: return
        // STRING: GAME 0x006aa43c
        "EVENT-GET-ARROW";
    case 33: return
        // STRING: GAME 0x006aa428
        "EVENT-SEES-BRAWL";
    case 34: return
        // STRING: GAME 0x006aa41c
        "CALL-ALERT";
    case 35: return
        // STRING: GAME 0x006aa408
        "CALL-COMBAT-ALERT";
    case 36: return
        // STRING: GAME 0x006aa3fc
        "CALL-HEY";
    case 37: return
        // STRING: GAME 0x006aa3f0
        "CALL-HINT";
    case 38: return
        // STRING: GAME 0x006aa3dc
        "CALL-INSTRUCTION";
    case 39: return
        // STRING: GAME 0x006aa3cc
        "CALL-LOOKTHERE";
    case 40: return
        // STRING: GAME 0x006aa3bc
        "CALL-COORDINATE";
    case 41: return
        // STRING: GAME 0x006aa3b0
        "CALL-REPORT";
    case 42: return
        // STRING: GAME 0x006aa39c
        "CALL-GO-TO-OFFICER";
    case 43: return
        // STRING: GAME 0x006aa380
        "CALL-MR-OFFICER-I-AM-BACK";
    case 44: return
        // STRING: GAME 0x006aa36c
        "CALL-CHARLY-IS-BACK";
    case 45: return
        // STRING: GAME 0x006aa354
        "CALL-PATROL-COORDINATE";
    case 46: return
        // STRING: GAME 0x006aa33c
        "CALL-TOWER-GUARD-ALERT";
    case 47: return
        // STRING: GAME 0x006aa320
        "CALL-TOWER-GUARD-CALLS-ME";
    case 48: return
        // STRING: GAME 0x006aa30c
        "CALL-FINISH-BRAWL";
    case 49: return
        // STRING: GAME 0x006aa2f8
        "CALL-YOU-JUST-WAIT";
    case 50: return
        // STRING: GAME 0x006aa2e0
        "EVENT-APPLE-CHASE-NEAR";
    case 51: return
        // STRING: GAME 0x006aa2cc
        "EVENT-DOOR-COMBAT";
    case 52: return
        // STRING: GAME 0x006aa2b4
        "EVENT-GALOPP-LOOP-END";
    case 53: return
        // STRING: GAME 0x006aa2a0
        "EVENT-SEES-SHADOW";
    case 54: return
        // STRING: GAME 0x006aa288
        "EVENT-ARROW-LAUNCHED";
    case 55: return
        // STRING: GAME 0x006aa27c
        "EVENT-STONE";
    case 56: return
        // STRING: GAME 0x006aa264
        "EVENT-ADVERSARY-WEAK";
    case 57: return
        // STRING: GAME 0x006aa248
        "EVENT-AFTER-COMBAT-INJURY";
    case 58: return
        // STRING: GAME 0x006aa22c
        "CALL-CLEAN-UP-AFTER-BRAWL";
    case 59: return
        // STRING: GAME 0x006aa21c
        "EVENT-MYTALK-1";
    case 60: return
        // STRING: GAME 0x006aa20c
        "EVENT-MYTALK-2";
    case 61: return
        // STRING: GAME 0x006aa1fc
        "EVENT-MYTALK-3";
    case 62: return
        // STRING: GAME 0x006aa1ec
        "CALL-YOURTALK-1";
    case 63: return
        // STRING: GAME 0x006aa1dc
        "CALL-YOURTALK-2";
    case 64: return
        // STRING: GAME 0x006aa1cc
        "CALL-YOURTALK-3";
    case 65: return
        // STRING: GAME 0x006aa1b8
        "EVENT-GOOD-STRIKE";
    case 66: return
        // STRING: GAME 0x006aa1a4
        "EVENT-LETHAL-STRIKE";
    case 67: return
        // STRING: GAME 0x006aa190
        "EVENT-ENEMY-NEAR";
    case 68: return
        // STRING: GAME 0x006aa180
        "EVENT-MYTALK-0";
    case 69: return
        // STRING: GAME 0x006aa170
        "CALL-YOURTALK-0";
    case 70: return
        // STRING: GAME 0x006aa164
        "EVENT-STOP";
    default: return
        // STRING: GAME 0x006aa158
        "EVENT-???";
    }
}

// FUNCTION: GAME 0x004207f0
std::string RHArtificialIntelligence::FUN_004207f0(int decision)
{
    switch (decision)
    {
    case 3: return
        // STRING: GAME 0x006aa88c
        "DECISION-CASSOS";
    case 4: return
        // STRING: GAME 0x006aa87c
        "DECISION-FIGHT";
    case 5: return
        // STRING: GAME 0x006aa868
        "DECISION-OBSERVE";
    case 6: return
        // STRING: GAME 0x006aa854
        "DECISION-RESERVE";
    case 7: return
        // STRING: GAME 0x006aa83c
        "DECISION-ALERT-SOLDIERS";
    case 8: return
        // STRING: GAME 0x006aa81c
        "DECISION-RUN-AND-ALERT-SOLDIERS";
    case 9: return
        // STRING: GAME 0x006aa80c
        "DECISION-MENACE";
    case 10: return
        // STRING: GAME 0x006aa7fc
        "DECISION-SHOOT";
    case 0xb: return
        // STRING: GAME 0x006aa7e0
        "DECISION-ARCHER-STEP-BACK";
    case 0xc: return
        // STRING: GAME 0x006aa7c8
        "DECISION-LOOK-4-HELP";
    case 0xd: return
        // STRING: GAME 0x006aa79c
        "DECISION-LOOK-4-HELP-IF-NOBODY-ELSE-DOES";
    case 0xe: return
        // STRING: GAME 0x006aa778
        "DECISION-COVER-BEHIND-SHIELD-BEARER";
    case 0xf: return
        // STRING: GAME 0x006aa758
        "DECISION-TOO-PROUD-TO-ATTACK";
    case 0x10: return
        // STRING: GAME 0x006aa73c
        "DECISION-TOWER-GUARD-ALERT";
    case 0x11: return
        // STRING: GAME 0x006aa71c
        "DECISION-TOWER-GUARD-OBSERVE";
    case 0x12: return
        // STRING: GAME 0x006aa704
        "DECISION-ARCHER-OBSERVE";
    case 0x13: return
        // STRING: GAME 0x006aa6e4
        "DECISION-RUN-TO-ARCHERY-POINT";
    case 0x14: return
        // STRING: GAME 0x006aa6c8
        "DECISION-RUN-FOR-NEW-ARROWS";
    case 0x15: return
        // STRING: GAME 0x006aa6b0
        "DECISION-LAST-RESERVE";
    default: return
        // STRING: GAME 0x006aa6a0
        "DECISION-???";
    }
}

// FUNCTION: GAME 0x00420d40
std::string FUN_00420d40(int remark)
{
    switch (remark)
    {
    case 0: return
        // STRING: GAME 0x006ab3d8
        "Ca va?";
    case 1: return
        // STRING: GAME 0x006ab3cc
        "Leve-toi!";
    case 2: return
        // STRING: GAME 0x006ab3bc
        "Il est mort!";
    case 3: return
        // STRING: GAME 0x006ab3a0
        "Declinez votre identite! ";
    case 4: return
        // STRING: GAME 0x006ab398
        "Halte!";
    case 5: return
        // STRING: GAME 0x006ab388
        "Defends-toi !";
    case 6: return
        // STRING: GAME 0x006ab378
        "Allez, viens!";
    case 7: return
        // STRING: GAME 0x006ab36c
        "Hahaaaaa!";
    case 8: return
        // STRING: GAME 0x006ab358
        "Gibier de Potence!";
    case 9: return
        // STRING: GAME 0x006ab34c
        "A l'assaut!";
    case 10: return
        // STRING: GAME 0x006ab33c
        "Un de moins!";
    case 11: return
        // STRING: GAME 0x006ab328
        "Il est trop fort !";
    case 12: return
        // STRING: GAME 0x006ab320
        "Sire!";
    case 13: return
        // STRING: GAME 0x006ab308
        "Sire, un cadavre, Sire!";
    case 14: return
        // STRING: GAME 0x006ab2ec
        "Sire, des ennemis, Sire!";
    case 15: return
        // STRING: GAME 0x006ab2d0
        "Sire, un probleme, Sire !";
    case 16: return
        // STRING: GAME 0x006ab2a8
        "Sire, un garde manque a l'appel, Sire!";
    case 17: return
        // STRING: GAME 0x006ab294
        "Sire, la-bas, Sire!";
    case 18: return
        // STRING: GAME 0x006ab278
        "Sire, A vos ordres, Sire!";
    case 19: return
        // STRING: GAME 0x006ab25c
        "Sire, il n'y a rien, Sire!";
    case 20: return
        // STRING: GAME 0x006ab250
        "Sire, je...";
    case 21: return
        // STRING: GAME 0x006ab244
        "O\371 est-il?";
    case 22: return
        // STRING: GAME 0x006ab22c
        "Je ne le trouve pas!";
    case 23: return
        // STRING: GAME 0x006ab21c
        "O\371 etais-tu?  ";
    case 24: return
        // STRING: GAME 0x006ab1f4
        "L'officier te demande!\t\t\t\t\t\t\t\t\t\t\t\t\t\t";
    case 25: return
        // STRING: GAME 0x006ab1d0
        "Bon sang de guepe!\t\t\t\t\t\t\t\t\t\t\t\t\t\t";
    case 26: return
        // STRING: GAME 0x006ab1a4
        "Au secours! Sortez-moi d'ici!\t\t\t\t\t\t\t\t\t\t\t\t\t\t";
    case 27: return
        // STRING: GAME 0x006ab198
        "Aidons-les!";
    case 28: return
        // STRING: GAME 0x006ab18c
        "Qu'est-ce |";
    case 29: return
        // STRING: GAME 0x006ab184
        "Ouille!";
    case 30: return
        // STRING: GAME 0x006ab178
        "Ahhhh...";
    case 31: return
        // STRING: GAME 0x006ab164
        " Alagrll mmf rgh";
    case 32: return
        // STRING: GAME 0x006ab158
        "Mohfefour!";
    case 33: return
        // STRING: GAME 0x006ab140
        "Qu'est-ce que c'est?";
    case 34: return
        // STRING: GAME 0x006ab128
        "Hmm! Ca c'est gentil!";
    case 35: return
        // STRING: GAME 0x006ab10c
        "On ne boit pas en service !";
    case 36: return
        // STRING: GAME 0x006ab0d4
        " HUPS On ne boit pas HUPS pendant le s... HUPS service!";
    case 37: return
        // STRING: GAME 0x006ab0c4
        "Qui a lance ca?";
    case 38: return
        // STRING: GAME 0x006ab0b0
        "Encore ces gamins!";
    case 39: return
        // STRING: GAME 0x006ab098
        "Tu vas voir, chenapan !";
    case 40: return
        // STRING: GAME 0x006ab088
        "Ah, de l'or!";
    case 41: return
        // STRING: GAME 0x006ab068
        "Cet argent ne m'appartient pas!";
    case 42: return
        // STRING: GAME 0x006ab054
        "Eh! C'est a moi!";
    case 43: return
        // STRING: GAME 0x006ab034
        "Ah! C'est donc lui qui l'avait!";
    case 44: return
        // STRING: GAME 0x006ab020
        "C'est pas lui...";
    case 45: return
        // STRING: GAME 0x006aaff8
        "Il faut que je retourne a mon poste...";
    case 46: return
        // STRING: GAME 0x006aafd8
        "Allons chercher des secours!";
    case 47: return
        // STRING: GAME 0x006aafc8
        "Qui va la?...";
    case 48: return
        // STRING: GAME 0x006aafbc
        "Controle!";
    case 49: return
        // STRING: GAME 0x006aafac
        "J'en tiens un!";
    case 50: return
        // STRING: GAME 0x006aaf8c
        "Sire, il vous a insulte, Sire!";
    case 51: return
        // STRING: GAME 0x006aaf78
        "Alerte!!! Alerte!!!";
    case 52: return
        // STRING: GAME 0x006aaf4c
        "A couvert! Ils ont des arcs!\t\t\t\t\t\t\t\t\t\t\t\t\t\t";
    case 53: return
        // STRING: GAME 0x006aaf40
        "En ligne!";
    case 54: return
        // STRING: GAME 0x006aaf28
        "Les archers, derriere!";
    case 55: return
        // STRING: GAME 0x006aaf00
        "Montrez-moi ce que vous savez faire!";
    case 56: return
        // STRING: GAME 0x006aaee4
        "Je vais vous montrer moi...";
    case 57: return
        // STRING: GAME 0x006aaec4
        "Qu'est-ce qu'ils font, encore?";
    case 58: return
        // STRING: GAME 0x006aaeac
        "Hkhmmmm!\t\t\t\t\t\t\t\t\t\t\t\t\t\t";
    case 59: return
        // STRING: GAME 0x006aaea4
        "Halte !";
    case 60: return
        // STRING: GAME 0x006aae90
        "En avant, marche !";
    case 61: return
        // STRING: GAME 0x006aae78
        "Bande d'incapables !";
    case 62: return
        // STRING: GAME 0x006aae60
        "Qu' y a-t-il, Soldat?";
    case 63: return
        // STRING: GAME 0x006aae58
        "O\371 ?";
    case 64: return
        // STRING: GAME 0x006aae50
        "Rompez!";
    case 65: return
        // STRING: GAME 0x006aae48
        "Soldat!";
    case 66: return
        // STRING: GAME 0x006aae38
        "Va voir par la";
    case 67: return
        // STRING: GAME 0x006aae24
        "A moi, la garde!";
    case 68: return
        // STRING: GAME 0x006aae00
        "Examinez les alentours! Execution!";
    case 69: return
        // STRING: GAME 0x006aadd4
        "Trouvez-moi ce tire au flanc! Execution!";
    case 70: return
        // STRING: GAME 0x006aadb8
        "Alors? On quitte son poste?";
    case 71: return
        // STRING: GAME 0x006aad9c
        "Tu me feras trois jours!";
    case 72: return
        // STRING: GAME 0x006aad80
        "Soldats! A l'attaaaaque!!!";
    case 73: return
        // STRING: GAME 0x006aad5c
        "J'ai plus de fleches!\t\t\t\t\t\t\t\t\t\t\t\t\t\t";
    case 74: return
        // STRING: GAME 0x006aad54
        "hahaha";
    case 75: return
        // STRING: GAME 0x006aad38
        "Alors ca ressemble a ca?";
    case 76: return
        // STRING: GAME 0x006aad20
        "Bon sang! Il a disparu!";
    case 77: return
        // STRING: GAME 0x006aad14
        "J'y vais!";
    case 78: return
        // STRING: GAME 0x006aad04
        "Oh, le pauvre!";
    case 79: return
        // STRING: GAME 0x006aacf0
        "Mais il est mort!";
    case 80: return
        // STRING: GAME 0x006aace0
        "Eh, le garde! ";
    case 81: return
        // STRING: GAME 0x006aacc8
        "Y sont passes par la!";
    case 82: return
        // STRING: GAME 0x006aacb8
        "Qu'il est beau!";
    case 83: return
        // STRING: GAME 0x006aacac
        "A l'aide!";
    case 84: return
        // STRING: GAME 0x006aaca4
        "Pitie!";
    case 85: return
        // STRING: GAME 0x006aac98
        "hennnfff";
    case 86: return
        // STRING: GAME 0x006aac84
        "Oh, merci, merci";
    case 87: return
        // STRING: GAME 0x006aac6c
        "C'est affreux, affreux";
    case 88: return
        // STRING: GAME 0x006aac48
        "Une bonne chopine, ca rechauffe...";
    case 89: return
        // STRING: GAME 0x006aac24
        "Non, ca me ferait perdre la tete...";
    case 90: return
        // STRING: GAME 0x006aabfc
        "Tiens? Elle a fini par en attraper un?";
    case 91: return
        // STRING: GAME 0x006aabe8
        "Mais qui a fait ca?";
    case 92: return
        // STRING: GAME 0x006aabcc
        "Oh, le vilain petit garcon!";
    case 93: return
        // STRING: GAME 0x006aabb4
        "Au secours, des guepes!";
    case 94: return
        // STRING: GAME 0x006aab90
        "Arretes, mon mari va t'entendre!";
    case 95: return
        // STRING: GAME 0x006aab78
        "Quelle bande de brutes!";
    case 96: return
        // STRING: GAME 0x006aab64
        "Oh! Quelle chance!";
    case 97: return
        // STRING: GAME 0x006aab40
        "L'argent ne fait pas le bonheur...";
    case 98: return
        // STRING: GAME 0x006aab18
        "L'aumone, mon bon seigneur, l'aumone!";
    case 99: return
        // STRING: GAME 0x006aaaf4
        "Merci bien! Je vais vous dire...";
    case 100: return
        // STRING: GAME 0x006aaad0
        "Encore quelques sous, monseigneur?";
    case 101: return
        // STRING: GAME 0x006aaab8
        "Mon dernier conseil...";
    case 102: return
        // STRING: GAME 0x006aaaac
        "Oh, merci!";
    case 103: return
        // STRING: GAME 0x006aaa9c
        "Voila, voila";
    case 104: return
        // STRING: GAME 0x006aaa8c
        "C'etait pas moi";
    case 105: return
        // STRING: GAME 0x006aaa74
        "Tu m'attraperas pas!";
    case 106: return
        // STRING: GAME 0x006aaa60
        "Qu'on l'echarpe!";
    case 107: return
        // STRING: GAME 0x006aaa38
        "Ahhh! Poussez-vous, bande d'incapables!";
    case 108: return
        // STRING: GAME 0x006aaa24
        "Je vais t'ecraser!";
    case 109: return
        // STRING: GAME 0x006aaa1c
        "Argh!";
    case 110: return
        // STRING: GAME 0x006aaa04
        "Noir tout est si  noir";
    case 111: return
        // STRING: GAME 0x006aa9f0
        "Ca fait mal, hein?";
    case 112: return
        // STRING: GAME 0x006aa9c8
        "Je ne vais pas te tuer tout de suite...";
    case 113: return
        // STRING: GAME 0x006aa9b8
        "Pff trop facile";
    case 114: return
        // STRING: GAME 0x006aa98c
        "Une bataille! Qu'on me donne une bataille!";
    case 115: return
        // STRING: GAME 0x006aa958
        "De la biere Tiede! Je ferait fouetter cet impudent!";
    case 116: return
        // STRING: GAME 0x006aa93c
        "Ah! Quelle idee grotesque!";
    case 117: return
        // STRING: GAME 0x006aa908
        "Une pomme? J'ai demande du CHEVREUIL que diable!";
    case 118: return
        // STRING: GAME 0x006aa8e4
        "Des guepes? Hmm C'est une idee...";
    case 119: return
        // STRING: GAME 0x006aa8ac
        "Hmm Si un serviteur la ramasse, je le ferais fouetter..";
    default: return
        // STRING: GAME 0x006aa89c
        " ........... ";
    }
}

extern "C" int __cdecl rand();

// FUNCTION: GAME 0x00419c50
unsigned char RHArtificialIntelligence::Unk00419c50()
{
    if (*(char *)((char *)this + 0x25f))
    {
        *(char *)((char *)this + 0x25f) = 0;
        return *(char *)((char *)this + 0x25e);
    }
    return (unsigned char)(rand() % 100 + 1);
}

// FUNCTION: GAME 0x00419c80
unsigned char RHArtificialIntelligence::Unk00419c80()
{
    if (!*(char *)((char *)this + 0x25f))
    {
        int value = rand();
        *(char *)((char *)this + 0x25f) = 1;
        *(char *)((char *)this + 0x25e) = (char)(value % 100 + 1);
    }
    return *(char *)((char *)this + 0x25e);
}

// FUNCTION: GAME 0x0041ab10
void RHArtificialIntelligence::Unk0041ab10(unsigned short direction)
{
    *(unsigned short *)((char *)this + 0x346) = direction;
    if (*(int *)((char *)this + 0x14) == 0x18)
        Unk00412f70(direction, 0);
}
#include "RHElementActorNPC.h"

// FUNCTION: GAME 0x0048d020
void RHElementActorNPC::FUN_0048d020()
{
    m_204 = true;
    FUN_0046bcb0(7);
    m_204 = false;
}


// FUNCTION: GAME 0x00550660
int RHPath::Unk00550660(int value)
{
    if (!(*(char *)((char *)this + 2) && value == 2) && (*(char *)((char *)this + 2) || value != 1))
        return 1;
    return 0;
}
