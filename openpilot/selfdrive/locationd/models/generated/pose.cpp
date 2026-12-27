#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_1277089689434648517) {
   out_1277089689434648517[0] = delta_x[0] + nom_x[0];
   out_1277089689434648517[1] = delta_x[1] + nom_x[1];
   out_1277089689434648517[2] = delta_x[2] + nom_x[2];
   out_1277089689434648517[3] = delta_x[3] + nom_x[3];
   out_1277089689434648517[4] = delta_x[4] + nom_x[4];
   out_1277089689434648517[5] = delta_x[5] + nom_x[5];
   out_1277089689434648517[6] = delta_x[6] + nom_x[6];
   out_1277089689434648517[7] = delta_x[7] + nom_x[7];
   out_1277089689434648517[8] = delta_x[8] + nom_x[8];
   out_1277089689434648517[9] = delta_x[9] + nom_x[9];
   out_1277089689434648517[10] = delta_x[10] + nom_x[10];
   out_1277089689434648517[11] = delta_x[11] + nom_x[11];
   out_1277089689434648517[12] = delta_x[12] + nom_x[12];
   out_1277089689434648517[13] = delta_x[13] + nom_x[13];
   out_1277089689434648517[14] = delta_x[14] + nom_x[14];
   out_1277089689434648517[15] = delta_x[15] + nom_x[15];
   out_1277089689434648517[16] = delta_x[16] + nom_x[16];
   out_1277089689434648517[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3441798519387189957) {
   out_3441798519387189957[0] = -nom_x[0] + true_x[0];
   out_3441798519387189957[1] = -nom_x[1] + true_x[1];
   out_3441798519387189957[2] = -nom_x[2] + true_x[2];
   out_3441798519387189957[3] = -nom_x[3] + true_x[3];
   out_3441798519387189957[4] = -nom_x[4] + true_x[4];
   out_3441798519387189957[5] = -nom_x[5] + true_x[5];
   out_3441798519387189957[6] = -nom_x[6] + true_x[6];
   out_3441798519387189957[7] = -nom_x[7] + true_x[7];
   out_3441798519387189957[8] = -nom_x[8] + true_x[8];
   out_3441798519387189957[9] = -nom_x[9] + true_x[9];
   out_3441798519387189957[10] = -nom_x[10] + true_x[10];
   out_3441798519387189957[11] = -nom_x[11] + true_x[11];
   out_3441798519387189957[12] = -nom_x[12] + true_x[12];
   out_3441798519387189957[13] = -nom_x[13] + true_x[13];
   out_3441798519387189957[14] = -nom_x[14] + true_x[14];
   out_3441798519387189957[15] = -nom_x[15] + true_x[15];
   out_3441798519387189957[16] = -nom_x[16] + true_x[16];
   out_3441798519387189957[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1104147086694277025) {
   out_1104147086694277025[0] = 1.0;
   out_1104147086694277025[1] = 0.0;
   out_1104147086694277025[2] = 0.0;
   out_1104147086694277025[3] = 0.0;
   out_1104147086694277025[4] = 0.0;
   out_1104147086694277025[5] = 0.0;
   out_1104147086694277025[6] = 0.0;
   out_1104147086694277025[7] = 0.0;
   out_1104147086694277025[8] = 0.0;
   out_1104147086694277025[9] = 0.0;
   out_1104147086694277025[10] = 0.0;
   out_1104147086694277025[11] = 0.0;
   out_1104147086694277025[12] = 0.0;
   out_1104147086694277025[13] = 0.0;
   out_1104147086694277025[14] = 0.0;
   out_1104147086694277025[15] = 0.0;
   out_1104147086694277025[16] = 0.0;
   out_1104147086694277025[17] = 0.0;
   out_1104147086694277025[18] = 0.0;
   out_1104147086694277025[19] = 1.0;
   out_1104147086694277025[20] = 0.0;
   out_1104147086694277025[21] = 0.0;
   out_1104147086694277025[22] = 0.0;
   out_1104147086694277025[23] = 0.0;
   out_1104147086694277025[24] = 0.0;
   out_1104147086694277025[25] = 0.0;
   out_1104147086694277025[26] = 0.0;
   out_1104147086694277025[27] = 0.0;
   out_1104147086694277025[28] = 0.0;
   out_1104147086694277025[29] = 0.0;
   out_1104147086694277025[30] = 0.0;
   out_1104147086694277025[31] = 0.0;
   out_1104147086694277025[32] = 0.0;
   out_1104147086694277025[33] = 0.0;
   out_1104147086694277025[34] = 0.0;
   out_1104147086694277025[35] = 0.0;
   out_1104147086694277025[36] = 0.0;
   out_1104147086694277025[37] = 0.0;
   out_1104147086694277025[38] = 1.0;
   out_1104147086694277025[39] = 0.0;
   out_1104147086694277025[40] = 0.0;
   out_1104147086694277025[41] = 0.0;
   out_1104147086694277025[42] = 0.0;
   out_1104147086694277025[43] = 0.0;
   out_1104147086694277025[44] = 0.0;
   out_1104147086694277025[45] = 0.0;
   out_1104147086694277025[46] = 0.0;
   out_1104147086694277025[47] = 0.0;
   out_1104147086694277025[48] = 0.0;
   out_1104147086694277025[49] = 0.0;
   out_1104147086694277025[50] = 0.0;
   out_1104147086694277025[51] = 0.0;
   out_1104147086694277025[52] = 0.0;
   out_1104147086694277025[53] = 0.0;
   out_1104147086694277025[54] = 0.0;
   out_1104147086694277025[55] = 0.0;
   out_1104147086694277025[56] = 0.0;
   out_1104147086694277025[57] = 1.0;
   out_1104147086694277025[58] = 0.0;
   out_1104147086694277025[59] = 0.0;
   out_1104147086694277025[60] = 0.0;
   out_1104147086694277025[61] = 0.0;
   out_1104147086694277025[62] = 0.0;
   out_1104147086694277025[63] = 0.0;
   out_1104147086694277025[64] = 0.0;
   out_1104147086694277025[65] = 0.0;
   out_1104147086694277025[66] = 0.0;
   out_1104147086694277025[67] = 0.0;
   out_1104147086694277025[68] = 0.0;
   out_1104147086694277025[69] = 0.0;
   out_1104147086694277025[70] = 0.0;
   out_1104147086694277025[71] = 0.0;
   out_1104147086694277025[72] = 0.0;
   out_1104147086694277025[73] = 0.0;
   out_1104147086694277025[74] = 0.0;
   out_1104147086694277025[75] = 0.0;
   out_1104147086694277025[76] = 1.0;
   out_1104147086694277025[77] = 0.0;
   out_1104147086694277025[78] = 0.0;
   out_1104147086694277025[79] = 0.0;
   out_1104147086694277025[80] = 0.0;
   out_1104147086694277025[81] = 0.0;
   out_1104147086694277025[82] = 0.0;
   out_1104147086694277025[83] = 0.0;
   out_1104147086694277025[84] = 0.0;
   out_1104147086694277025[85] = 0.0;
   out_1104147086694277025[86] = 0.0;
   out_1104147086694277025[87] = 0.0;
   out_1104147086694277025[88] = 0.0;
   out_1104147086694277025[89] = 0.0;
   out_1104147086694277025[90] = 0.0;
   out_1104147086694277025[91] = 0.0;
   out_1104147086694277025[92] = 0.0;
   out_1104147086694277025[93] = 0.0;
   out_1104147086694277025[94] = 0.0;
   out_1104147086694277025[95] = 1.0;
   out_1104147086694277025[96] = 0.0;
   out_1104147086694277025[97] = 0.0;
   out_1104147086694277025[98] = 0.0;
   out_1104147086694277025[99] = 0.0;
   out_1104147086694277025[100] = 0.0;
   out_1104147086694277025[101] = 0.0;
   out_1104147086694277025[102] = 0.0;
   out_1104147086694277025[103] = 0.0;
   out_1104147086694277025[104] = 0.0;
   out_1104147086694277025[105] = 0.0;
   out_1104147086694277025[106] = 0.0;
   out_1104147086694277025[107] = 0.0;
   out_1104147086694277025[108] = 0.0;
   out_1104147086694277025[109] = 0.0;
   out_1104147086694277025[110] = 0.0;
   out_1104147086694277025[111] = 0.0;
   out_1104147086694277025[112] = 0.0;
   out_1104147086694277025[113] = 0.0;
   out_1104147086694277025[114] = 1.0;
   out_1104147086694277025[115] = 0.0;
   out_1104147086694277025[116] = 0.0;
   out_1104147086694277025[117] = 0.0;
   out_1104147086694277025[118] = 0.0;
   out_1104147086694277025[119] = 0.0;
   out_1104147086694277025[120] = 0.0;
   out_1104147086694277025[121] = 0.0;
   out_1104147086694277025[122] = 0.0;
   out_1104147086694277025[123] = 0.0;
   out_1104147086694277025[124] = 0.0;
   out_1104147086694277025[125] = 0.0;
   out_1104147086694277025[126] = 0.0;
   out_1104147086694277025[127] = 0.0;
   out_1104147086694277025[128] = 0.0;
   out_1104147086694277025[129] = 0.0;
   out_1104147086694277025[130] = 0.0;
   out_1104147086694277025[131] = 0.0;
   out_1104147086694277025[132] = 0.0;
   out_1104147086694277025[133] = 1.0;
   out_1104147086694277025[134] = 0.0;
   out_1104147086694277025[135] = 0.0;
   out_1104147086694277025[136] = 0.0;
   out_1104147086694277025[137] = 0.0;
   out_1104147086694277025[138] = 0.0;
   out_1104147086694277025[139] = 0.0;
   out_1104147086694277025[140] = 0.0;
   out_1104147086694277025[141] = 0.0;
   out_1104147086694277025[142] = 0.0;
   out_1104147086694277025[143] = 0.0;
   out_1104147086694277025[144] = 0.0;
   out_1104147086694277025[145] = 0.0;
   out_1104147086694277025[146] = 0.0;
   out_1104147086694277025[147] = 0.0;
   out_1104147086694277025[148] = 0.0;
   out_1104147086694277025[149] = 0.0;
   out_1104147086694277025[150] = 0.0;
   out_1104147086694277025[151] = 0.0;
   out_1104147086694277025[152] = 1.0;
   out_1104147086694277025[153] = 0.0;
   out_1104147086694277025[154] = 0.0;
   out_1104147086694277025[155] = 0.0;
   out_1104147086694277025[156] = 0.0;
   out_1104147086694277025[157] = 0.0;
   out_1104147086694277025[158] = 0.0;
   out_1104147086694277025[159] = 0.0;
   out_1104147086694277025[160] = 0.0;
   out_1104147086694277025[161] = 0.0;
   out_1104147086694277025[162] = 0.0;
   out_1104147086694277025[163] = 0.0;
   out_1104147086694277025[164] = 0.0;
   out_1104147086694277025[165] = 0.0;
   out_1104147086694277025[166] = 0.0;
   out_1104147086694277025[167] = 0.0;
   out_1104147086694277025[168] = 0.0;
   out_1104147086694277025[169] = 0.0;
   out_1104147086694277025[170] = 0.0;
   out_1104147086694277025[171] = 1.0;
   out_1104147086694277025[172] = 0.0;
   out_1104147086694277025[173] = 0.0;
   out_1104147086694277025[174] = 0.0;
   out_1104147086694277025[175] = 0.0;
   out_1104147086694277025[176] = 0.0;
   out_1104147086694277025[177] = 0.0;
   out_1104147086694277025[178] = 0.0;
   out_1104147086694277025[179] = 0.0;
   out_1104147086694277025[180] = 0.0;
   out_1104147086694277025[181] = 0.0;
   out_1104147086694277025[182] = 0.0;
   out_1104147086694277025[183] = 0.0;
   out_1104147086694277025[184] = 0.0;
   out_1104147086694277025[185] = 0.0;
   out_1104147086694277025[186] = 0.0;
   out_1104147086694277025[187] = 0.0;
   out_1104147086694277025[188] = 0.0;
   out_1104147086694277025[189] = 0.0;
   out_1104147086694277025[190] = 1.0;
   out_1104147086694277025[191] = 0.0;
   out_1104147086694277025[192] = 0.0;
   out_1104147086694277025[193] = 0.0;
   out_1104147086694277025[194] = 0.0;
   out_1104147086694277025[195] = 0.0;
   out_1104147086694277025[196] = 0.0;
   out_1104147086694277025[197] = 0.0;
   out_1104147086694277025[198] = 0.0;
   out_1104147086694277025[199] = 0.0;
   out_1104147086694277025[200] = 0.0;
   out_1104147086694277025[201] = 0.0;
   out_1104147086694277025[202] = 0.0;
   out_1104147086694277025[203] = 0.0;
   out_1104147086694277025[204] = 0.0;
   out_1104147086694277025[205] = 0.0;
   out_1104147086694277025[206] = 0.0;
   out_1104147086694277025[207] = 0.0;
   out_1104147086694277025[208] = 0.0;
   out_1104147086694277025[209] = 1.0;
   out_1104147086694277025[210] = 0.0;
   out_1104147086694277025[211] = 0.0;
   out_1104147086694277025[212] = 0.0;
   out_1104147086694277025[213] = 0.0;
   out_1104147086694277025[214] = 0.0;
   out_1104147086694277025[215] = 0.0;
   out_1104147086694277025[216] = 0.0;
   out_1104147086694277025[217] = 0.0;
   out_1104147086694277025[218] = 0.0;
   out_1104147086694277025[219] = 0.0;
   out_1104147086694277025[220] = 0.0;
   out_1104147086694277025[221] = 0.0;
   out_1104147086694277025[222] = 0.0;
   out_1104147086694277025[223] = 0.0;
   out_1104147086694277025[224] = 0.0;
   out_1104147086694277025[225] = 0.0;
   out_1104147086694277025[226] = 0.0;
   out_1104147086694277025[227] = 0.0;
   out_1104147086694277025[228] = 1.0;
   out_1104147086694277025[229] = 0.0;
   out_1104147086694277025[230] = 0.0;
   out_1104147086694277025[231] = 0.0;
   out_1104147086694277025[232] = 0.0;
   out_1104147086694277025[233] = 0.0;
   out_1104147086694277025[234] = 0.0;
   out_1104147086694277025[235] = 0.0;
   out_1104147086694277025[236] = 0.0;
   out_1104147086694277025[237] = 0.0;
   out_1104147086694277025[238] = 0.0;
   out_1104147086694277025[239] = 0.0;
   out_1104147086694277025[240] = 0.0;
   out_1104147086694277025[241] = 0.0;
   out_1104147086694277025[242] = 0.0;
   out_1104147086694277025[243] = 0.0;
   out_1104147086694277025[244] = 0.0;
   out_1104147086694277025[245] = 0.0;
   out_1104147086694277025[246] = 0.0;
   out_1104147086694277025[247] = 1.0;
   out_1104147086694277025[248] = 0.0;
   out_1104147086694277025[249] = 0.0;
   out_1104147086694277025[250] = 0.0;
   out_1104147086694277025[251] = 0.0;
   out_1104147086694277025[252] = 0.0;
   out_1104147086694277025[253] = 0.0;
   out_1104147086694277025[254] = 0.0;
   out_1104147086694277025[255] = 0.0;
   out_1104147086694277025[256] = 0.0;
   out_1104147086694277025[257] = 0.0;
   out_1104147086694277025[258] = 0.0;
   out_1104147086694277025[259] = 0.0;
   out_1104147086694277025[260] = 0.0;
   out_1104147086694277025[261] = 0.0;
   out_1104147086694277025[262] = 0.0;
   out_1104147086694277025[263] = 0.0;
   out_1104147086694277025[264] = 0.0;
   out_1104147086694277025[265] = 0.0;
   out_1104147086694277025[266] = 1.0;
   out_1104147086694277025[267] = 0.0;
   out_1104147086694277025[268] = 0.0;
   out_1104147086694277025[269] = 0.0;
   out_1104147086694277025[270] = 0.0;
   out_1104147086694277025[271] = 0.0;
   out_1104147086694277025[272] = 0.0;
   out_1104147086694277025[273] = 0.0;
   out_1104147086694277025[274] = 0.0;
   out_1104147086694277025[275] = 0.0;
   out_1104147086694277025[276] = 0.0;
   out_1104147086694277025[277] = 0.0;
   out_1104147086694277025[278] = 0.0;
   out_1104147086694277025[279] = 0.0;
   out_1104147086694277025[280] = 0.0;
   out_1104147086694277025[281] = 0.0;
   out_1104147086694277025[282] = 0.0;
   out_1104147086694277025[283] = 0.0;
   out_1104147086694277025[284] = 0.0;
   out_1104147086694277025[285] = 1.0;
   out_1104147086694277025[286] = 0.0;
   out_1104147086694277025[287] = 0.0;
   out_1104147086694277025[288] = 0.0;
   out_1104147086694277025[289] = 0.0;
   out_1104147086694277025[290] = 0.0;
   out_1104147086694277025[291] = 0.0;
   out_1104147086694277025[292] = 0.0;
   out_1104147086694277025[293] = 0.0;
   out_1104147086694277025[294] = 0.0;
   out_1104147086694277025[295] = 0.0;
   out_1104147086694277025[296] = 0.0;
   out_1104147086694277025[297] = 0.0;
   out_1104147086694277025[298] = 0.0;
   out_1104147086694277025[299] = 0.0;
   out_1104147086694277025[300] = 0.0;
   out_1104147086694277025[301] = 0.0;
   out_1104147086694277025[302] = 0.0;
   out_1104147086694277025[303] = 0.0;
   out_1104147086694277025[304] = 1.0;
   out_1104147086694277025[305] = 0.0;
   out_1104147086694277025[306] = 0.0;
   out_1104147086694277025[307] = 0.0;
   out_1104147086694277025[308] = 0.0;
   out_1104147086694277025[309] = 0.0;
   out_1104147086694277025[310] = 0.0;
   out_1104147086694277025[311] = 0.0;
   out_1104147086694277025[312] = 0.0;
   out_1104147086694277025[313] = 0.0;
   out_1104147086694277025[314] = 0.0;
   out_1104147086694277025[315] = 0.0;
   out_1104147086694277025[316] = 0.0;
   out_1104147086694277025[317] = 0.0;
   out_1104147086694277025[318] = 0.0;
   out_1104147086694277025[319] = 0.0;
   out_1104147086694277025[320] = 0.0;
   out_1104147086694277025[321] = 0.0;
   out_1104147086694277025[322] = 0.0;
   out_1104147086694277025[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6023923951671917457) {
   out_6023923951671917457[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6023923951671917457[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6023923951671917457[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6023923951671917457[3] = dt*state[12] + state[3];
   out_6023923951671917457[4] = dt*state[13] + state[4];
   out_6023923951671917457[5] = dt*state[14] + state[5];
   out_6023923951671917457[6] = state[6];
   out_6023923951671917457[7] = state[7];
   out_6023923951671917457[8] = state[8];
   out_6023923951671917457[9] = state[9];
   out_6023923951671917457[10] = state[10];
   out_6023923951671917457[11] = state[11];
   out_6023923951671917457[12] = state[12];
   out_6023923951671917457[13] = state[13];
   out_6023923951671917457[14] = state[14];
   out_6023923951671917457[15] = state[15];
   out_6023923951671917457[16] = state[16];
   out_6023923951671917457[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4378161179752583858) {
   out_4378161179752583858[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4378161179752583858[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4378161179752583858[2] = 0;
   out_4378161179752583858[3] = 0;
   out_4378161179752583858[4] = 0;
   out_4378161179752583858[5] = 0;
   out_4378161179752583858[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4378161179752583858[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4378161179752583858[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4378161179752583858[9] = 0;
   out_4378161179752583858[10] = 0;
   out_4378161179752583858[11] = 0;
   out_4378161179752583858[12] = 0;
   out_4378161179752583858[13] = 0;
   out_4378161179752583858[14] = 0;
   out_4378161179752583858[15] = 0;
   out_4378161179752583858[16] = 0;
   out_4378161179752583858[17] = 0;
   out_4378161179752583858[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4378161179752583858[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4378161179752583858[20] = 0;
   out_4378161179752583858[21] = 0;
   out_4378161179752583858[22] = 0;
   out_4378161179752583858[23] = 0;
   out_4378161179752583858[24] = 0;
   out_4378161179752583858[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4378161179752583858[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4378161179752583858[27] = 0;
   out_4378161179752583858[28] = 0;
   out_4378161179752583858[29] = 0;
   out_4378161179752583858[30] = 0;
   out_4378161179752583858[31] = 0;
   out_4378161179752583858[32] = 0;
   out_4378161179752583858[33] = 0;
   out_4378161179752583858[34] = 0;
   out_4378161179752583858[35] = 0;
   out_4378161179752583858[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4378161179752583858[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4378161179752583858[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4378161179752583858[39] = 0;
   out_4378161179752583858[40] = 0;
   out_4378161179752583858[41] = 0;
   out_4378161179752583858[42] = 0;
   out_4378161179752583858[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4378161179752583858[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4378161179752583858[45] = 0;
   out_4378161179752583858[46] = 0;
   out_4378161179752583858[47] = 0;
   out_4378161179752583858[48] = 0;
   out_4378161179752583858[49] = 0;
   out_4378161179752583858[50] = 0;
   out_4378161179752583858[51] = 0;
   out_4378161179752583858[52] = 0;
   out_4378161179752583858[53] = 0;
   out_4378161179752583858[54] = 0;
   out_4378161179752583858[55] = 0;
   out_4378161179752583858[56] = 0;
   out_4378161179752583858[57] = 1;
   out_4378161179752583858[58] = 0;
   out_4378161179752583858[59] = 0;
   out_4378161179752583858[60] = 0;
   out_4378161179752583858[61] = 0;
   out_4378161179752583858[62] = 0;
   out_4378161179752583858[63] = 0;
   out_4378161179752583858[64] = 0;
   out_4378161179752583858[65] = 0;
   out_4378161179752583858[66] = dt;
   out_4378161179752583858[67] = 0;
   out_4378161179752583858[68] = 0;
   out_4378161179752583858[69] = 0;
   out_4378161179752583858[70] = 0;
   out_4378161179752583858[71] = 0;
   out_4378161179752583858[72] = 0;
   out_4378161179752583858[73] = 0;
   out_4378161179752583858[74] = 0;
   out_4378161179752583858[75] = 0;
   out_4378161179752583858[76] = 1;
   out_4378161179752583858[77] = 0;
   out_4378161179752583858[78] = 0;
   out_4378161179752583858[79] = 0;
   out_4378161179752583858[80] = 0;
   out_4378161179752583858[81] = 0;
   out_4378161179752583858[82] = 0;
   out_4378161179752583858[83] = 0;
   out_4378161179752583858[84] = 0;
   out_4378161179752583858[85] = dt;
   out_4378161179752583858[86] = 0;
   out_4378161179752583858[87] = 0;
   out_4378161179752583858[88] = 0;
   out_4378161179752583858[89] = 0;
   out_4378161179752583858[90] = 0;
   out_4378161179752583858[91] = 0;
   out_4378161179752583858[92] = 0;
   out_4378161179752583858[93] = 0;
   out_4378161179752583858[94] = 0;
   out_4378161179752583858[95] = 1;
   out_4378161179752583858[96] = 0;
   out_4378161179752583858[97] = 0;
   out_4378161179752583858[98] = 0;
   out_4378161179752583858[99] = 0;
   out_4378161179752583858[100] = 0;
   out_4378161179752583858[101] = 0;
   out_4378161179752583858[102] = 0;
   out_4378161179752583858[103] = 0;
   out_4378161179752583858[104] = dt;
   out_4378161179752583858[105] = 0;
   out_4378161179752583858[106] = 0;
   out_4378161179752583858[107] = 0;
   out_4378161179752583858[108] = 0;
   out_4378161179752583858[109] = 0;
   out_4378161179752583858[110] = 0;
   out_4378161179752583858[111] = 0;
   out_4378161179752583858[112] = 0;
   out_4378161179752583858[113] = 0;
   out_4378161179752583858[114] = 1;
   out_4378161179752583858[115] = 0;
   out_4378161179752583858[116] = 0;
   out_4378161179752583858[117] = 0;
   out_4378161179752583858[118] = 0;
   out_4378161179752583858[119] = 0;
   out_4378161179752583858[120] = 0;
   out_4378161179752583858[121] = 0;
   out_4378161179752583858[122] = 0;
   out_4378161179752583858[123] = 0;
   out_4378161179752583858[124] = 0;
   out_4378161179752583858[125] = 0;
   out_4378161179752583858[126] = 0;
   out_4378161179752583858[127] = 0;
   out_4378161179752583858[128] = 0;
   out_4378161179752583858[129] = 0;
   out_4378161179752583858[130] = 0;
   out_4378161179752583858[131] = 0;
   out_4378161179752583858[132] = 0;
   out_4378161179752583858[133] = 1;
   out_4378161179752583858[134] = 0;
   out_4378161179752583858[135] = 0;
   out_4378161179752583858[136] = 0;
   out_4378161179752583858[137] = 0;
   out_4378161179752583858[138] = 0;
   out_4378161179752583858[139] = 0;
   out_4378161179752583858[140] = 0;
   out_4378161179752583858[141] = 0;
   out_4378161179752583858[142] = 0;
   out_4378161179752583858[143] = 0;
   out_4378161179752583858[144] = 0;
   out_4378161179752583858[145] = 0;
   out_4378161179752583858[146] = 0;
   out_4378161179752583858[147] = 0;
   out_4378161179752583858[148] = 0;
   out_4378161179752583858[149] = 0;
   out_4378161179752583858[150] = 0;
   out_4378161179752583858[151] = 0;
   out_4378161179752583858[152] = 1;
   out_4378161179752583858[153] = 0;
   out_4378161179752583858[154] = 0;
   out_4378161179752583858[155] = 0;
   out_4378161179752583858[156] = 0;
   out_4378161179752583858[157] = 0;
   out_4378161179752583858[158] = 0;
   out_4378161179752583858[159] = 0;
   out_4378161179752583858[160] = 0;
   out_4378161179752583858[161] = 0;
   out_4378161179752583858[162] = 0;
   out_4378161179752583858[163] = 0;
   out_4378161179752583858[164] = 0;
   out_4378161179752583858[165] = 0;
   out_4378161179752583858[166] = 0;
   out_4378161179752583858[167] = 0;
   out_4378161179752583858[168] = 0;
   out_4378161179752583858[169] = 0;
   out_4378161179752583858[170] = 0;
   out_4378161179752583858[171] = 1;
   out_4378161179752583858[172] = 0;
   out_4378161179752583858[173] = 0;
   out_4378161179752583858[174] = 0;
   out_4378161179752583858[175] = 0;
   out_4378161179752583858[176] = 0;
   out_4378161179752583858[177] = 0;
   out_4378161179752583858[178] = 0;
   out_4378161179752583858[179] = 0;
   out_4378161179752583858[180] = 0;
   out_4378161179752583858[181] = 0;
   out_4378161179752583858[182] = 0;
   out_4378161179752583858[183] = 0;
   out_4378161179752583858[184] = 0;
   out_4378161179752583858[185] = 0;
   out_4378161179752583858[186] = 0;
   out_4378161179752583858[187] = 0;
   out_4378161179752583858[188] = 0;
   out_4378161179752583858[189] = 0;
   out_4378161179752583858[190] = 1;
   out_4378161179752583858[191] = 0;
   out_4378161179752583858[192] = 0;
   out_4378161179752583858[193] = 0;
   out_4378161179752583858[194] = 0;
   out_4378161179752583858[195] = 0;
   out_4378161179752583858[196] = 0;
   out_4378161179752583858[197] = 0;
   out_4378161179752583858[198] = 0;
   out_4378161179752583858[199] = 0;
   out_4378161179752583858[200] = 0;
   out_4378161179752583858[201] = 0;
   out_4378161179752583858[202] = 0;
   out_4378161179752583858[203] = 0;
   out_4378161179752583858[204] = 0;
   out_4378161179752583858[205] = 0;
   out_4378161179752583858[206] = 0;
   out_4378161179752583858[207] = 0;
   out_4378161179752583858[208] = 0;
   out_4378161179752583858[209] = 1;
   out_4378161179752583858[210] = 0;
   out_4378161179752583858[211] = 0;
   out_4378161179752583858[212] = 0;
   out_4378161179752583858[213] = 0;
   out_4378161179752583858[214] = 0;
   out_4378161179752583858[215] = 0;
   out_4378161179752583858[216] = 0;
   out_4378161179752583858[217] = 0;
   out_4378161179752583858[218] = 0;
   out_4378161179752583858[219] = 0;
   out_4378161179752583858[220] = 0;
   out_4378161179752583858[221] = 0;
   out_4378161179752583858[222] = 0;
   out_4378161179752583858[223] = 0;
   out_4378161179752583858[224] = 0;
   out_4378161179752583858[225] = 0;
   out_4378161179752583858[226] = 0;
   out_4378161179752583858[227] = 0;
   out_4378161179752583858[228] = 1;
   out_4378161179752583858[229] = 0;
   out_4378161179752583858[230] = 0;
   out_4378161179752583858[231] = 0;
   out_4378161179752583858[232] = 0;
   out_4378161179752583858[233] = 0;
   out_4378161179752583858[234] = 0;
   out_4378161179752583858[235] = 0;
   out_4378161179752583858[236] = 0;
   out_4378161179752583858[237] = 0;
   out_4378161179752583858[238] = 0;
   out_4378161179752583858[239] = 0;
   out_4378161179752583858[240] = 0;
   out_4378161179752583858[241] = 0;
   out_4378161179752583858[242] = 0;
   out_4378161179752583858[243] = 0;
   out_4378161179752583858[244] = 0;
   out_4378161179752583858[245] = 0;
   out_4378161179752583858[246] = 0;
   out_4378161179752583858[247] = 1;
   out_4378161179752583858[248] = 0;
   out_4378161179752583858[249] = 0;
   out_4378161179752583858[250] = 0;
   out_4378161179752583858[251] = 0;
   out_4378161179752583858[252] = 0;
   out_4378161179752583858[253] = 0;
   out_4378161179752583858[254] = 0;
   out_4378161179752583858[255] = 0;
   out_4378161179752583858[256] = 0;
   out_4378161179752583858[257] = 0;
   out_4378161179752583858[258] = 0;
   out_4378161179752583858[259] = 0;
   out_4378161179752583858[260] = 0;
   out_4378161179752583858[261] = 0;
   out_4378161179752583858[262] = 0;
   out_4378161179752583858[263] = 0;
   out_4378161179752583858[264] = 0;
   out_4378161179752583858[265] = 0;
   out_4378161179752583858[266] = 1;
   out_4378161179752583858[267] = 0;
   out_4378161179752583858[268] = 0;
   out_4378161179752583858[269] = 0;
   out_4378161179752583858[270] = 0;
   out_4378161179752583858[271] = 0;
   out_4378161179752583858[272] = 0;
   out_4378161179752583858[273] = 0;
   out_4378161179752583858[274] = 0;
   out_4378161179752583858[275] = 0;
   out_4378161179752583858[276] = 0;
   out_4378161179752583858[277] = 0;
   out_4378161179752583858[278] = 0;
   out_4378161179752583858[279] = 0;
   out_4378161179752583858[280] = 0;
   out_4378161179752583858[281] = 0;
   out_4378161179752583858[282] = 0;
   out_4378161179752583858[283] = 0;
   out_4378161179752583858[284] = 0;
   out_4378161179752583858[285] = 1;
   out_4378161179752583858[286] = 0;
   out_4378161179752583858[287] = 0;
   out_4378161179752583858[288] = 0;
   out_4378161179752583858[289] = 0;
   out_4378161179752583858[290] = 0;
   out_4378161179752583858[291] = 0;
   out_4378161179752583858[292] = 0;
   out_4378161179752583858[293] = 0;
   out_4378161179752583858[294] = 0;
   out_4378161179752583858[295] = 0;
   out_4378161179752583858[296] = 0;
   out_4378161179752583858[297] = 0;
   out_4378161179752583858[298] = 0;
   out_4378161179752583858[299] = 0;
   out_4378161179752583858[300] = 0;
   out_4378161179752583858[301] = 0;
   out_4378161179752583858[302] = 0;
   out_4378161179752583858[303] = 0;
   out_4378161179752583858[304] = 1;
   out_4378161179752583858[305] = 0;
   out_4378161179752583858[306] = 0;
   out_4378161179752583858[307] = 0;
   out_4378161179752583858[308] = 0;
   out_4378161179752583858[309] = 0;
   out_4378161179752583858[310] = 0;
   out_4378161179752583858[311] = 0;
   out_4378161179752583858[312] = 0;
   out_4378161179752583858[313] = 0;
   out_4378161179752583858[314] = 0;
   out_4378161179752583858[315] = 0;
   out_4378161179752583858[316] = 0;
   out_4378161179752583858[317] = 0;
   out_4378161179752583858[318] = 0;
   out_4378161179752583858[319] = 0;
   out_4378161179752583858[320] = 0;
   out_4378161179752583858[321] = 0;
   out_4378161179752583858[322] = 0;
   out_4378161179752583858[323] = 1;
}
void h_4(double *state, double *unused, double *out_4138800665812071367) {
   out_4138800665812071367[0] = state[6] + state[9];
   out_4138800665812071367[1] = state[7] + state[10];
   out_4138800665812071367[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6952228893446235746) {
   out_6952228893446235746[0] = 0;
   out_6952228893446235746[1] = 0;
   out_6952228893446235746[2] = 0;
   out_6952228893446235746[3] = 0;
   out_6952228893446235746[4] = 0;
   out_6952228893446235746[5] = 0;
   out_6952228893446235746[6] = 1;
   out_6952228893446235746[7] = 0;
   out_6952228893446235746[8] = 0;
   out_6952228893446235746[9] = 1;
   out_6952228893446235746[10] = 0;
   out_6952228893446235746[11] = 0;
   out_6952228893446235746[12] = 0;
   out_6952228893446235746[13] = 0;
   out_6952228893446235746[14] = 0;
   out_6952228893446235746[15] = 0;
   out_6952228893446235746[16] = 0;
   out_6952228893446235746[17] = 0;
   out_6952228893446235746[18] = 0;
   out_6952228893446235746[19] = 0;
   out_6952228893446235746[20] = 0;
   out_6952228893446235746[21] = 0;
   out_6952228893446235746[22] = 0;
   out_6952228893446235746[23] = 0;
   out_6952228893446235746[24] = 0;
   out_6952228893446235746[25] = 1;
   out_6952228893446235746[26] = 0;
   out_6952228893446235746[27] = 0;
   out_6952228893446235746[28] = 1;
   out_6952228893446235746[29] = 0;
   out_6952228893446235746[30] = 0;
   out_6952228893446235746[31] = 0;
   out_6952228893446235746[32] = 0;
   out_6952228893446235746[33] = 0;
   out_6952228893446235746[34] = 0;
   out_6952228893446235746[35] = 0;
   out_6952228893446235746[36] = 0;
   out_6952228893446235746[37] = 0;
   out_6952228893446235746[38] = 0;
   out_6952228893446235746[39] = 0;
   out_6952228893446235746[40] = 0;
   out_6952228893446235746[41] = 0;
   out_6952228893446235746[42] = 0;
   out_6952228893446235746[43] = 0;
   out_6952228893446235746[44] = 1;
   out_6952228893446235746[45] = 0;
   out_6952228893446235746[46] = 0;
   out_6952228893446235746[47] = 1;
   out_6952228893446235746[48] = 0;
   out_6952228893446235746[49] = 0;
   out_6952228893446235746[50] = 0;
   out_6952228893446235746[51] = 0;
   out_6952228893446235746[52] = 0;
   out_6952228893446235746[53] = 0;
}
void h_10(double *state, double *unused, double *out_6610440440203971921) {
   out_6610440440203971921[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6610440440203971921[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6610440440203971921[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7082222131796527657) {
   out_7082222131796527657[0] = 0;
   out_7082222131796527657[1] = 9.8100000000000005*cos(state[1]);
   out_7082222131796527657[2] = 0;
   out_7082222131796527657[3] = 0;
   out_7082222131796527657[4] = -state[8];
   out_7082222131796527657[5] = state[7];
   out_7082222131796527657[6] = 0;
   out_7082222131796527657[7] = state[5];
   out_7082222131796527657[8] = -state[4];
   out_7082222131796527657[9] = 0;
   out_7082222131796527657[10] = 0;
   out_7082222131796527657[11] = 0;
   out_7082222131796527657[12] = 1;
   out_7082222131796527657[13] = 0;
   out_7082222131796527657[14] = 0;
   out_7082222131796527657[15] = 1;
   out_7082222131796527657[16] = 0;
   out_7082222131796527657[17] = 0;
   out_7082222131796527657[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7082222131796527657[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7082222131796527657[20] = 0;
   out_7082222131796527657[21] = state[8];
   out_7082222131796527657[22] = 0;
   out_7082222131796527657[23] = -state[6];
   out_7082222131796527657[24] = -state[5];
   out_7082222131796527657[25] = 0;
   out_7082222131796527657[26] = state[3];
   out_7082222131796527657[27] = 0;
   out_7082222131796527657[28] = 0;
   out_7082222131796527657[29] = 0;
   out_7082222131796527657[30] = 0;
   out_7082222131796527657[31] = 1;
   out_7082222131796527657[32] = 0;
   out_7082222131796527657[33] = 0;
   out_7082222131796527657[34] = 1;
   out_7082222131796527657[35] = 0;
   out_7082222131796527657[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7082222131796527657[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7082222131796527657[38] = 0;
   out_7082222131796527657[39] = -state[7];
   out_7082222131796527657[40] = state[6];
   out_7082222131796527657[41] = 0;
   out_7082222131796527657[42] = state[4];
   out_7082222131796527657[43] = -state[3];
   out_7082222131796527657[44] = 0;
   out_7082222131796527657[45] = 0;
   out_7082222131796527657[46] = 0;
   out_7082222131796527657[47] = 0;
   out_7082222131796527657[48] = 0;
   out_7082222131796527657[49] = 0;
   out_7082222131796527657[50] = 1;
   out_7082222131796527657[51] = 0;
   out_7082222131796527657[52] = 0;
   out_7082222131796527657[53] = 1;
}
void h_13(double *state, double *unused, double *out_2159140317515969440) {
   out_2159140317515969440[0] = state[3];
   out_2159140317515969440[1] = state[4];
   out_2159140317515969440[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3739955068113902945) {
   out_3739955068113902945[0] = 0;
   out_3739955068113902945[1] = 0;
   out_3739955068113902945[2] = 0;
   out_3739955068113902945[3] = 1;
   out_3739955068113902945[4] = 0;
   out_3739955068113902945[5] = 0;
   out_3739955068113902945[6] = 0;
   out_3739955068113902945[7] = 0;
   out_3739955068113902945[8] = 0;
   out_3739955068113902945[9] = 0;
   out_3739955068113902945[10] = 0;
   out_3739955068113902945[11] = 0;
   out_3739955068113902945[12] = 0;
   out_3739955068113902945[13] = 0;
   out_3739955068113902945[14] = 0;
   out_3739955068113902945[15] = 0;
   out_3739955068113902945[16] = 0;
   out_3739955068113902945[17] = 0;
   out_3739955068113902945[18] = 0;
   out_3739955068113902945[19] = 0;
   out_3739955068113902945[20] = 0;
   out_3739955068113902945[21] = 0;
   out_3739955068113902945[22] = 1;
   out_3739955068113902945[23] = 0;
   out_3739955068113902945[24] = 0;
   out_3739955068113902945[25] = 0;
   out_3739955068113902945[26] = 0;
   out_3739955068113902945[27] = 0;
   out_3739955068113902945[28] = 0;
   out_3739955068113902945[29] = 0;
   out_3739955068113902945[30] = 0;
   out_3739955068113902945[31] = 0;
   out_3739955068113902945[32] = 0;
   out_3739955068113902945[33] = 0;
   out_3739955068113902945[34] = 0;
   out_3739955068113902945[35] = 0;
   out_3739955068113902945[36] = 0;
   out_3739955068113902945[37] = 0;
   out_3739955068113902945[38] = 0;
   out_3739955068113902945[39] = 0;
   out_3739955068113902945[40] = 0;
   out_3739955068113902945[41] = 1;
   out_3739955068113902945[42] = 0;
   out_3739955068113902945[43] = 0;
   out_3739955068113902945[44] = 0;
   out_3739955068113902945[45] = 0;
   out_3739955068113902945[46] = 0;
   out_3739955068113902945[47] = 0;
   out_3739955068113902945[48] = 0;
   out_3739955068113902945[49] = 0;
   out_3739955068113902945[50] = 0;
   out_3739955068113902945[51] = 0;
   out_3739955068113902945[52] = 0;
   out_3739955068113902945[53] = 0;
}
void h_14(double *state, double *unused, double *out_895796900011398287) {
   out_895796900011398287[0] = state[6];
   out_895796900011398287[1] = state[7];
   out_895796900011398287[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2988988037106751217) {
   out_2988988037106751217[0] = 0;
   out_2988988037106751217[1] = 0;
   out_2988988037106751217[2] = 0;
   out_2988988037106751217[3] = 0;
   out_2988988037106751217[4] = 0;
   out_2988988037106751217[5] = 0;
   out_2988988037106751217[6] = 1;
   out_2988988037106751217[7] = 0;
   out_2988988037106751217[8] = 0;
   out_2988988037106751217[9] = 0;
   out_2988988037106751217[10] = 0;
   out_2988988037106751217[11] = 0;
   out_2988988037106751217[12] = 0;
   out_2988988037106751217[13] = 0;
   out_2988988037106751217[14] = 0;
   out_2988988037106751217[15] = 0;
   out_2988988037106751217[16] = 0;
   out_2988988037106751217[17] = 0;
   out_2988988037106751217[18] = 0;
   out_2988988037106751217[19] = 0;
   out_2988988037106751217[20] = 0;
   out_2988988037106751217[21] = 0;
   out_2988988037106751217[22] = 0;
   out_2988988037106751217[23] = 0;
   out_2988988037106751217[24] = 0;
   out_2988988037106751217[25] = 1;
   out_2988988037106751217[26] = 0;
   out_2988988037106751217[27] = 0;
   out_2988988037106751217[28] = 0;
   out_2988988037106751217[29] = 0;
   out_2988988037106751217[30] = 0;
   out_2988988037106751217[31] = 0;
   out_2988988037106751217[32] = 0;
   out_2988988037106751217[33] = 0;
   out_2988988037106751217[34] = 0;
   out_2988988037106751217[35] = 0;
   out_2988988037106751217[36] = 0;
   out_2988988037106751217[37] = 0;
   out_2988988037106751217[38] = 0;
   out_2988988037106751217[39] = 0;
   out_2988988037106751217[40] = 0;
   out_2988988037106751217[41] = 0;
   out_2988988037106751217[42] = 0;
   out_2988988037106751217[43] = 0;
   out_2988988037106751217[44] = 1;
   out_2988988037106751217[45] = 0;
   out_2988988037106751217[46] = 0;
   out_2988988037106751217[47] = 0;
   out_2988988037106751217[48] = 0;
   out_2988988037106751217[49] = 0;
   out_2988988037106751217[50] = 0;
   out_2988988037106751217[51] = 0;
   out_2988988037106751217[52] = 0;
   out_2988988037106751217[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_1277089689434648517) {
  err_fun(nom_x, delta_x, out_1277089689434648517);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3441798519387189957) {
  inv_err_fun(nom_x, true_x, out_3441798519387189957);
}
void pose_H_mod_fun(double *state, double *out_1104147086694277025) {
  H_mod_fun(state, out_1104147086694277025);
}
void pose_f_fun(double *state, double dt, double *out_6023923951671917457) {
  f_fun(state,  dt, out_6023923951671917457);
}
void pose_F_fun(double *state, double dt, double *out_4378161179752583858) {
  F_fun(state,  dt, out_4378161179752583858);
}
void pose_h_4(double *state, double *unused, double *out_4138800665812071367) {
  h_4(state, unused, out_4138800665812071367);
}
void pose_H_4(double *state, double *unused, double *out_6952228893446235746) {
  H_4(state, unused, out_6952228893446235746);
}
void pose_h_10(double *state, double *unused, double *out_6610440440203971921) {
  h_10(state, unused, out_6610440440203971921);
}
void pose_H_10(double *state, double *unused, double *out_7082222131796527657) {
  H_10(state, unused, out_7082222131796527657);
}
void pose_h_13(double *state, double *unused, double *out_2159140317515969440) {
  h_13(state, unused, out_2159140317515969440);
}
void pose_H_13(double *state, double *unused, double *out_3739955068113902945) {
  H_13(state, unused, out_3739955068113902945);
}
void pose_h_14(double *state, double *unused, double *out_895796900011398287) {
  h_14(state, unused, out_895796900011398287);
}
void pose_H_14(double *state, double *unused, double *out_2988988037106751217) {
  H_14(state, unused, out_2988988037106751217);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
