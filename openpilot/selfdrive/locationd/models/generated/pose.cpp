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
void err_fun(double *nom_x, double *delta_x, double *out_3185261032155722407) {
   out_3185261032155722407[0] = delta_x[0] + nom_x[0];
   out_3185261032155722407[1] = delta_x[1] + nom_x[1];
   out_3185261032155722407[2] = delta_x[2] + nom_x[2];
   out_3185261032155722407[3] = delta_x[3] + nom_x[3];
   out_3185261032155722407[4] = delta_x[4] + nom_x[4];
   out_3185261032155722407[5] = delta_x[5] + nom_x[5];
   out_3185261032155722407[6] = delta_x[6] + nom_x[6];
   out_3185261032155722407[7] = delta_x[7] + nom_x[7];
   out_3185261032155722407[8] = delta_x[8] + nom_x[8];
   out_3185261032155722407[9] = delta_x[9] + nom_x[9];
   out_3185261032155722407[10] = delta_x[10] + nom_x[10];
   out_3185261032155722407[11] = delta_x[11] + nom_x[11];
   out_3185261032155722407[12] = delta_x[12] + nom_x[12];
   out_3185261032155722407[13] = delta_x[13] + nom_x[13];
   out_3185261032155722407[14] = delta_x[14] + nom_x[14];
   out_3185261032155722407[15] = delta_x[15] + nom_x[15];
   out_3185261032155722407[16] = delta_x[16] + nom_x[16];
   out_3185261032155722407[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8574306497444685668) {
   out_8574306497444685668[0] = -nom_x[0] + true_x[0];
   out_8574306497444685668[1] = -nom_x[1] + true_x[1];
   out_8574306497444685668[2] = -nom_x[2] + true_x[2];
   out_8574306497444685668[3] = -nom_x[3] + true_x[3];
   out_8574306497444685668[4] = -nom_x[4] + true_x[4];
   out_8574306497444685668[5] = -nom_x[5] + true_x[5];
   out_8574306497444685668[6] = -nom_x[6] + true_x[6];
   out_8574306497444685668[7] = -nom_x[7] + true_x[7];
   out_8574306497444685668[8] = -nom_x[8] + true_x[8];
   out_8574306497444685668[9] = -nom_x[9] + true_x[9];
   out_8574306497444685668[10] = -nom_x[10] + true_x[10];
   out_8574306497444685668[11] = -nom_x[11] + true_x[11];
   out_8574306497444685668[12] = -nom_x[12] + true_x[12];
   out_8574306497444685668[13] = -nom_x[13] + true_x[13];
   out_8574306497444685668[14] = -nom_x[14] + true_x[14];
   out_8574306497444685668[15] = -nom_x[15] + true_x[15];
   out_8574306497444685668[16] = -nom_x[16] + true_x[16];
   out_8574306497444685668[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1656195111553657874) {
   out_1656195111553657874[0] = 1.0;
   out_1656195111553657874[1] = 0.0;
   out_1656195111553657874[2] = 0.0;
   out_1656195111553657874[3] = 0.0;
   out_1656195111553657874[4] = 0.0;
   out_1656195111553657874[5] = 0.0;
   out_1656195111553657874[6] = 0.0;
   out_1656195111553657874[7] = 0.0;
   out_1656195111553657874[8] = 0.0;
   out_1656195111553657874[9] = 0.0;
   out_1656195111553657874[10] = 0.0;
   out_1656195111553657874[11] = 0.0;
   out_1656195111553657874[12] = 0.0;
   out_1656195111553657874[13] = 0.0;
   out_1656195111553657874[14] = 0.0;
   out_1656195111553657874[15] = 0.0;
   out_1656195111553657874[16] = 0.0;
   out_1656195111553657874[17] = 0.0;
   out_1656195111553657874[18] = 0.0;
   out_1656195111553657874[19] = 1.0;
   out_1656195111553657874[20] = 0.0;
   out_1656195111553657874[21] = 0.0;
   out_1656195111553657874[22] = 0.0;
   out_1656195111553657874[23] = 0.0;
   out_1656195111553657874[24] = 0.0;
   out_1656195111553657874[25] = 0.0;
   out_1656195111553657874[26] = 0.0;
   out_1656195111553657874[27] = 0.0;
   out_1656195111553657874[28] = 0.0;
   out_1656195111553657874[29] = 0.0;
   out_1656195111553657874[30] = 0.0;
   out_1656195111553657874[31] = 0.0;
   out_1656195111553657874[32] = 0.0;
   out_1656195111553657874[33] = 0.0;
   out_1656195111553657874[34] = 0.0;
   out_1656195111553657874[35] = 0.0;
   out_1656195111553657874[36] = 0.0;
   out_1656195111553657874[37] = 0.0;
   out_1656195111553657874[38] = 1.0;
   out_1656195111553657874[39] = 0.0;
   out_1656195111553657874[40] = 0.0;
   out_1656195111553657874[41] = 0.0;
   out_1656195111553657874[42] = 0.0;
   out_1656195111553657874[43] = 0.0;
   out_1656195111553657874[44] = 0.0;
   out_1656195111553657874[45] = 0.0;
   out_1656195111553657874[46] = 0.0;
   out_1656195111553657874[47] = 0.0;
   out_1656195111553657874[48] = 0.0;
   out_1656195111553657874[49] = 0.0;
   out_1656195111553657874[50] = 0.0;
   out_1656195111553657874[51] = 0.0;
   out_1656195111553657874[52] = 0.0;
   out_1656195111553657874[53] = 0.0;
   out_1656195111553657874[54] = 0.0;
   out_1656195111553657874[55] = 0.0;
   out_1656195111553657874[56] = 0.0;
   out_1656195111553657874[57] = 1.0;
   out_1656195111553657874[58] = 0.0;
   out_1656195111553657874[59] = 0.0;
   out_1656195111553657874[60] = 0.0;
   out_1656195111553657874[61] = 0.0;
   out_1656195111553657874[62] = 0.0;
   out_1656195111553657874[63] = 0.0;
   out_1656195111553657874[64] = 0.0;
   out_1656195111553657874[65] = 0.0;
   out_1656195111553657874[66] = 0.0;
   out_1656195111553657874[67] = 0.0;
   out_1656195111553657874[68] = 0.0;
   out_1656195111553657874[69] = 0.0;
   out_1656195111553657874[70] = 0.0;
   out_1656195111553657874[71] = 0.0;
   out_1656195111553657874[72] = 0.0;
   out_1656195111553657874[73] = 0.0;
   out_1656195111553657874[74] = 0.0;
   out_1656195111553657874[75] = 0.0;
   out_1656195111553657874[76] = 1.0;
   out_1656195111553657874[77] = 0.0;
   out_1656195111553657874[78] = 0.0;
   out_1656195111553657874[79] = 0.0;
   out_1656195111553657874[80] = 0.0;
   out_1656195111553657874[81] = 0.0;
   out_1656195111553657874[82] = 0.0;
   out_1656195111553657874[83] = 0.0;
   out_1656195111553657874[84] = 0.0;
   out_1656195111553657874[85] = 0.0;
   out_1656195111553657874[86] = 0.0;
   out_1656195111553657874[87] = 0.0;
   out_1656195111553657874[88] = 0.0;
   out_1656195111553657874[89] = 0.0;
   out_1656195111553657874[90] = 0.0;
   out_1656195111553657874[91] = 0.0;
   out_1656195111553657874[92] = 0.0;
   out_1656195111553657874[93] = 0.0;
   out_1656195111553657874[94] = 0.0;
   out_1656195111553657874[95] = 1.0;
   out_1656195111553657874[96] = 0.0;
   out_1656195111553657874[97] = 0.0;
   out_1656195111553657874[98] = 0.0;
   out_1656195111553657874[99] = 0.0;
   out_1656195111553657874[100] = 0.0;
   out_1656195111553657874[101] = 0.0;
   out_1656195111553657874[102] = 0.0;
   out_1656195111553657874[103] = 0.0;
   out_1656195111553657874[104] = 0.0;
   out_1656195111553657874[105] = 0.0;
   out_1656195111553657874[106] = 0.0;
   out_1656195111553657874[107] = 0.0;
   out_1656195111553657874[108] = 0.0;
   out_1656195111553657874[109] = 0.0;
   out_1656195111553657874[110] = 0.0;
   out_1656195111553657874[111] = 0.0;
   out_1656195111553657874[112] = 0.0;
   out_1656195111553657874[113] = 0.0;
   out_1656195111553657874[114] = 1.0;
   out_1656195111553657874[115] = 0.0;
   out_1656195111553657874[116] = 0.0;
   out_1656195111553657874[117] = 0.0;
   out_1656195111553657874[118] = 0.0;
   out_1656195111553657874[119] = 0.0;
   out_1656195111553657874[120] = 0.0;
   out_1656195111553657874[121] = 0.0;
   out_1656195111553657874[122] = 0.0;
   out_1656195111553657874[123] = 0.0;
   out_1656195111553657874[124] = 0.0;
   out_1656195111553657874[125] = 0.0;
   out_1656195111553657874[126] = 0.0;
   out_1656195111553657874[127] = 0.0;
   out_1656195111553657874[128] = 0.0;
   out_1656195111553657874[129] = 0.0;
   out_1656195111553657874[130] = 0.0;
   out_1656195111553657874[131] = 0.0;
   out_1656195111553657874[132] = 0.0;
   out_1656195111553657874[133] = 1.0;
   out_1656195111553657874[134] = 0.0;
   out_1656195111553657874[135] = 0.0;
   out_1656195111553657874[136] = 0.0;
   out_1656195111553657874[137] = 0.0;
   out_1656195111553657874[138] = 0.0;
   out_1656195111553657874[139] = 0.0;
   out_1656195111553657874[140] = 0.0;
   out_1656195111553657874[141] = 0.0;
   out_1656195111553657874[142] = 0.0;
   out_1656195111553657874[143] = 0.0;
   out_1656195111553657874[144] = 0.0;
   out_1656195111553657874[145] = 0.0;
   out_1656195111553657874[146] = 0.0;
   out_1656195111553657874[147] = 0.0;
   out_1656195111553657874[148] = 0.0;
   out_1656195111553657874[149] = 0.0;
   out_1656195111553657874[150] = 0.0;
   out_1656195111553657874[151] = 0.0;
   out_1656195111553657874[152] = 1.0;
   out_1656195111553657874[153] = 0.0;
   out_1656195111553657874[154] = 0.0;
   out_1656195111553657874[155] = 0.0;
   out_1656195111553657874[156] = 0.0;
   out_1656195111553657874[157] = 0.0;
   out_1656195111553657874[158] = 0.0;
   out_1656195111553657874[159] = 0.0;
   out_1656195111553657874[160] = 0.0;
   out_1656195111553657874[161] = 0.0;
   out_1656195111553657874[162] = 0.0;
   out_1656195111553657874[163] = 0.0;
   out_1656195111553657874[164] = 0.0;
   out_1656195111553657874[165] = 0.0;
   out_1656195111553657874[166] = 0.0;
   out_1656195111553657874[167] = 0.0;
   out_1656195111553657874[168] = 0.0;
   out_1656195111553657874[169] = 0.0;
   out_1656195111553657874[170] = 0.0;
   out_1656195111553657874[171] = 1.0;
   out_1656195111553657874[172] = 0.0;
   out_1656195111553657874[173] = 0.0;
   out_1656195111553657874[174] = 0.0;
   out_1656195111553657874[175] = 0.0;
   out_1656195111553657874[176] = 0.0;
   out_1656195111553657874[177] = 0.0;
   out_1656195111553657874[178] = 0.0;
   out_1656195111553657874[179] = 0.0;
   out_1656195111553657874[180] = 0.0;
   out_1656195111553657874[181] = 0.0;
   out_1656195111553657874[182] = 0.0;
   out_1656195111553657874[183] = 0.0;
   out_1656195111553657874[184] = 0.0;
   out_1656195111553657874[185] = 0.0;
   out_1656195111553657874[186] = 0.0;
   out_1656195111553657874[187] = 0.0;
   out_1656195111553657874[188] = 0.0;
   out_1656195111553657874[189] = 0.0;
   out_1656195111553657874[190] = 1.0;
   out_1656195111553657874[191] = 0.0;
   out_1656195111553657874[192] = 0.0;
   out_1656195111553657874[193] = 0.0;
   out_1656195111553657874[194] = 0.0;
   out_1656195111553657874[195] = 0.0;
   out_1656195111553657874[196] = 0.0;
   out_1656195111553657874[197] = 0.0;
   out_1656195111553657874[198] = 0.0;
   out_1656195111553657874[199] = 0.0;
   out_1656195111553657874[200] = 0.0;
   out_1656195111553657874[201] = 0.0;
   out_1656195111553657874[202] = 0.0;
   out_1656195111553657874[203] = 0.0;
   out_1656195111553657874[204] = 0.0;
   out_1656195111553657874[205] = 0.0;
   out_1656195111553657874[206] = 0.0;
   out_1656195111553657874[207] = 0.0;
   out_1656195111553657874[208] = 0.0;
   out_1656195111553657874[209] = 1.0;
   out_1656195111553657874[210] = 0.0;
   out_1656195111553657874[211] = 0.0;
   out_1656195111553657874[212] = 0.0;
   out_1656195111553657874[213] = 0.0;
   out_1656195111553657874[214] = 0.0;
   out_1656195111553657874[215] = 0.0;
   out_1656195111553657874[216] = 0.0;
   out_1656195111553657874[217] = 0.0;
   out_1656195111553657874[218] = 0.0;
   out_1656195111553657874[219] = 0.0;
   out_1656195111553657874[220] = 0.0;
   out_1656195111553657874[221] = 0.0;
   out_1656195111553657874[222] = 0.0;
   out_1656195111553657874[223] = 0.0;
   out_1656195111553657874[224] = 0.0;
   out_1656195111553657874[225] = 0.0;
   out_1656195111553657874[226] = 0.0;
   out_1656195111553657874[227] = 0.0;
   out_1656195111553657874[228] = 1.0;
   out_1656195111553657874[229] = 0.0;
   out_1656195111553657874[230] = 0.0;
   out_1656195111553657874[231] = 0.0;
   out_1656195111553657874[232] = 0.0;
   out_1656195111553657874[233] = 0.0;
   out_1656195111553657874[234] = 0.0;
   out_1656195111553657874[235] = 0.0;
   out_1656195111553657874[236] = 0.0;
   out_1656195111553657874[237] = 0.0;
   out_1656195111553657874[238] = 0.0;
   out_1656195111553657874[239] = 0.0;
   out_1656195111553657874[240] = 0.0;
   out_1656195111553657874[241] = 0.0;
   out_1656195111553657874[242] = 0.0;
   out_1656195111553657874[243] = 0.0;
   out_1656195111553657874[244] = 0.0;
   out_1656195111553657874[245] = 0.0;
   out_1656195111553657874[246] = 0.0;
   out_1656195111553657874[247] = 1.0;
   out_1656195111553657874[248] = 0.0;
   out_1656195111553657874[249] = 0.0;
   out_1656195111553657874[250] = 0.0;
   out_1656195111553657874[251] = 0.0;
   out_1656195111553657874[252] = 0.0;
   out_1656195111553657874[253] = 0.0;
   out_1656195111553657874[254] = 0.0;
   out_1656195111553657874[255] = 0.0;
   out_1656195111553657874[256] = 0.0;
   out_1656195111553657874[257] = 0.0;
   out_1656195111553657874[258] = 0.0;
   out_1656195111553657874[259] = 0.0;
   out_1656195111553657874[260] = 0.0;
   out_1656195111553657874[261] = 0.0;
   out_1656195111553657874[262] = 0.0;
   out_1656195111553657874[263] = 0.0;
   out_1656195111553657874[264] = 0.0;
   out_1656195111553657874[265] = 0.0;
   out_1656195111553657874[266] = 1.0;
   out_1656195111553657874[267] = 0.0;
   out_1656195111553657874[268] = 0.0;
   out_1656195111553657874[269] = 0.0;
   out_1656195111553657874[270] = 0.0;
   out_1656195111553657874[271] = 0.0;
   out_1656195111553657874[272] = 0.0;
   out_1656195111553657874[273] = 0.0;
   out_1656195111553657874[274] = 0.0;
   out_1656195111553657874[275] = 0.0;
   out_1656195111553657874[276] = 0.0;
   out_1656195111553657874[277] = 0.0;
   out_1656195111553657874[278] = 0.0;
   out_1656195111553657874[279] = 0.0;
   out_1656195111553657874[280] = 0.0;
   out_1656195111553657874[281] = 0.0;
   out_1656195111553657874[282] = 0.0;
   out_1656195111553657874[283] = 0.0;
   out_1656195111553657874[284] = 0.0;
   out_1656195111553657874[285] = 1.0;
   out_1656195111553657874[286] = 0.0;
   out_1656195111553657874[287] = 0.0;
   out_1656195111553657874[288] = 0.0;
   out_1656195111553657874[289] = 0.0;
   out_1656195111553657874[290] = 0.0;
   out_1656195111553657874[291] = 0.0;
   out_1656195111553657874[292] = 0.0;
   out_1656195111553657874[293] = 0.0;
   out_1656195111553657874[294] = 0.0;
   out_1656195111553657874[295] = 0.0;
   out_1656195111553657874[296] = 0.0;
   out_1656195111553657874[297] = 0.0;
   out_1656195111553657874[298] = 0.0;
   out_1656195111553657874[299] = 0.0;
   out_1656195111553657874[300] = 0.0;
   out_1656195111553657874[301] = 0.0;
   out_1656195111553657874[302] = 0.0;
   out_1656195111553657874[303] = 0.0;
   out_1656195111553657874[304] = 1.0;
   out_1656195111553657874[305] = 0.0;
   out_1656195111553657874[306] = 0.0;
   out_1656195111553657874[307] = 0.0;
   out_1656195111553657874[308] = 0.0;
   out_1656195111553657874[309] = 0.0;
   out_1656195111553657874[310] = 0.0;
   out_1656195111553657874[311] = 0.0;
   out_1656195111553657874[312] = 0.0;
   out_1656195111553657874[313] = 0.0;
   out_1656195111553657874[314] = 0.0;
   out_1656195111553657874[315] = 0.0;
   out_1656195111553657874[316] = 0.0;
   out_1656195111553657874[317] = 0.0;
   out_1656195111553657874[318] = 0.0;
   out_1656195111553657874[319] = 0.0;
   out_1656195111553657874[320] = 0.0;
   out_1656195111553657874[321] = 0.0;
   out_1656195111553657874[322] = 0.0;
   out_1656195111553657874[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_716836862390370116) {
   out_716836862390370116[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_716836862390370116[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_716836862390370116[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_716836862390370116[3] = dt*state[12] + state[3];
   out_716836862390370116[4] = dt*state[13] + state[4];
   out_716836862390370116[5] = dt*state[14] + state[5];
   out_716836862390370116[6] = state[6];
   out_716836862390370116[7] = state[7];
   out_716836862390370116[8] = state[8];
   out_716836862390370116[9] = state[9];
   out_716836862390370116[10] = state[10];
   out_716836862390370116[11] = state[11];
   out_716836862390370116[12] = state[12];
   out_716836862390370116[13] = state[13];
   out_716836862390370116[14] = state[14];
   out_716836862390370116[15] = state[15];
   out_716836862390370116[16] = state[16];
   out_716836862390370116[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2899707041170613230) {
   out_2899707041170613230[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2899707041170613230[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2899707041170613230[2] = 0;
   out_2899707041170613230[3] = 0;
   out_2899707041170613230[4] = 0;
   out_2899707041170613230[5] = 0;
   out_2899707041170613230[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2899707041170613230[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2899707041170613230[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2899707041170613230[9] = 0;
   out_2899707041170613230[10] = 0;
   out_2899707041170613230[11] = 0;
   out_2899707041170613230[12] = 0;
   out_2899707041170613230[13] = 0;
   out_2899707041170613230[14] = 0;
   out_2899707041170613230[15] = 0;
   out_2899707041170613230[16] = 0;
   out_2899707041170613230[17] = 0;
   out_2899707041170613230[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2899707041170613230[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2899707041170613230[20] = 0;
   out_2899707041170613230[21] = 0;
   out_2899707041170613230[22] = 0;
   out_2899707041170613230[23] = 0;
   out_2899707041170613230[24] = 0;
   out_2899707041170613230[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2899707041170613230[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2899707041170613230[27] = 0;
   out_2899707041170613230[28] = 0;
   out_2899707041170613230[29] = 0;
   out_2899707041170613230[30] = 0;
   out_2899707041170613230[31] = 0;
   out_2899707041170613230[32] = 0;
   out_2899707041170613230[33] = 0;
   out_2899707041170613230[34] = 0;
   out_2899707041170613230[35] = 0;
   out_2899707041170613230[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2899707041170613230[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2899707041170613230[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2899707041170613230[39] = 0;
   out_2899707041170613230[40] = 0;
   out_2899707041170613230[41] = 0;
   out_2899707041170613230[42] = 0;
   out_2899707041170613230[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2899707041170613230[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2899707041170613230[45] = 0;
   out_2899707041170613230[46] = 0;
   out_2899707041170613230[47] = 0;
   out_2899707041170613230[48] = 0;
   out_2899707041170613230[49] = 0;
   out_2899707041170613230[50] = 0;
   out_2899707041170613230[51] = 0;
   out_2899707041170613230[52] = 0;
   out_2899707041170613230[53] = 0;
   out_2899707041170613230[54] = 0;
   out_2899707041170613230[55] = 0;
   out_2899707041170613230[56] = 0;
   out_2899707041170613230[57] = 1;
   out_2899707041170613230[58] = 0;
   out_2899707041170613230[59] = 0;
   out_2899707041170613230[60] = 0;
   out_2899707041170613230[61] = 0;
   out_2899707041170613230[62] = 0;
   out_2899707041170613230[63] = 0;
   out_2899707041170613230[64] = 0;
   out_2899707041170613230[65] = 0;
   out_2899707041170613230[66] = dt;
   out_2899707041170613230[67] = 0;
   out_2899707041170613230[68] = 0;
   out_2899707041170613230[69] = 0;
   out_2899707041170613230[70] = 0;
   out_2899707041170613230[71] = 0;
   out_2899707041170613230[72] = 0;
   out_2899707041170613230[73] = 0;
   out_2899707041170613230[74] = 0;
   out_2899707041170613230[75] = 0;
   out_2899707041170613230[76] = 1;
   out_2899707041170613230[77] = 0;
   out_2899707041170613230[78] = 0;
   out_2899707041170613230[79] = 0;
   out_2899707041170613230[80] = 0;
   out_2899707041170613230[81] = 0;
   out_2899707041170613230[82] = 0;
   out_2899707041170613230[83] = 0;
   out_2899707041170613230[84] = 0;
   out_2899707041170613230[85] = dt;
   out_2899707041170613230[86] = 0;
   out_2899707041170613230[87] = 0;
   out_2899707041170613230[88] = 0;
   out_2899707041170613230[89] = 0;
   out_2899707041170613230[90] = 0;
   out_2899707041170613230[91] = 0;
   out_2899707041170613230[92] = 0;
   out_2899707041170613230[93] = 0;
   out_2899707041170613230[94] = 0;
   out_2899707041170613230[95] = 1;
   out_2899707041170613230[96] = 0;
   out_2899707041170613230[97] = 0;
   out_2899707041170613230[98] = 0;
   out_2899707041170613230[99] = 0;
   out_2899707041170613230[100] = 0;
   out_2899707041170613230[101] = 0;
   out_2899707041170613230[102] = 0;
   out_2899707041170613230[103] = 0;
   out_2899707041170613230[104] = dt;
   out_2899707041170613230[105] = 0;
   out_2899707041170613230[106] = 0;
   out_2899707041170613230[107] = 0;
   out_2899707041170613230[108] = 0;
   out_2899707041170613230[109] = 0;
   out_2899707041170613230[110] = 0;
   out_2899707041170613230[111] = 0;
   out_2899707041170613230[112] = 0;
   out_2899707041170613230[113] = 0;
   out_2899707041170613230[114] = 1;
   out_2899707041170613230[115] = 0;
   out_2899707041170613230[116] = 0;
   out_2899707041170613230[117] = 0;
   out_2899707041170613230[118] = 0;
   out_2899707041170613230[119] = 0;
   out_2899707041170613230[120] = 0;
   out_2899707041170613230[121] = 0;
   out_2899707041170613230[122] = 0;
   out_2899707041170613230[123] = 0;
   out_2899707041170613230[124] = 0;
   out_2899707041170613230[125] = 0;
   out_2899707041170613230[126] = 0;
   out_2899707041170613230[127] = 0;
   out_2899707041170613230[128] = 0;
   out_2899707041170613230[129] = 0;
   out_2899707041170613230[130] = 0;
   out_2899707041170613230[131] = 0;
   out_2899707041170613230[132] = 0;
   out_2899707041170613230[133] = 1;
   out_2899707041170613230[134] = 0;
   out_2899707041170613230[135] = 0;
   out_2899707041170613230[136] = 0;
   out_2899707041170613230[137] = 0;
   out_2899707041170613230[138] = 0;
   out_2899707041170613230[139] = 0;
   out_2899707041170613230[140] = 0;
   out_2899707041170613230[141] = 0;
   out_2899707041170613230[142] = 0;
   out_2899707041170613230[143] = 0;
   out_2899707041170613230[144] = 0;
   out_2899707041170613230[145] = 0;
   out_2899707041170613230[146] = 0;
   out_2899707041170613230[147] = 0;
   out_2899707041170613230[148] = 0;
   out_2899707041170613230[149] = 0;
   out_2899707041170613230[150] = 0;
   out_2899707041170613230[151] = 0;
   out_2899707041170613230[152] = 1;
   out_2899707041170613230[153] = 0;
   out_2899707041170613230[154] = 0;
   out_2899707041170613230[155] = 0;
   out_2899707041170613230[156] = 0;
   out_2899707041170613230[157] = 0;
   out_2899707041170613230[158] = 0;
   out_2899707041170613230[159] = 0;
   out_2899707041170613230[160] = 0;
   out_2899707041170613230[161] = 0;
   out_2899707041170613230[162] = 0;
   out_2899707041170613230[163] = 0;
   out_2899707041170613230[164] = 0;
   out_2899707041170613230[165] = 0;
   out_2899707041170613230[166] = 0;
   out_2899707041170613230[167] = 0;
   out_2899707041170613230[168] = 0;
   out_2899707041170613230[169] = 0;
   out_2899707041170613230[170] = 0;
   out_2899707041170613230[171] = 1;
   out_2899707041170613230[172] = 0;
   out_2899707041170613230[173] = 0;
   out_2899707041170613230[174] = 0;
   out_2899707041170613230[175] = 0;
   out_2899707041170613230[176] = 0;
   out_2899707041170613230[177] = 0;
   out_2899707041170613230[178] = 0;
   out_2899707041170613230[179] = 0;
   out_2899707041170613230[180] = 0;
   out_2899707041170613230[181] = 0;
   out_2899707041170613230[182] = 0;
   out_2899707041170613230[183] = 0;
   out_2899707041170613230[184] = 0;
   out_2899707041170613230[185] = 0;
   out_2899707041170613230[186] = 0;
   out_2899707041170613230[187] = 0;
   out_2899707041170613230[188] = 0;
   out_2899707041170613230[189] = 0;
   out_2899707041170613230[190] = 1;
   out_2899707041170613230[191] = 0;
   out_2899707041170613230[192] = 0;
   out_2899707041170613230[193] = 0;
   out_2899707041170613230[194] = 0;
   out_2899707041170613230[195] = 0;
   out_2899707041170613230[196] = 0;
   out_2899707041170613230[197] = 0;
   out_2899707041170613230[198] = 0;
   out_2899707041170613230[199] = 0;
   out_2899707041170613230[200] = 0;
   out_2899707041170613230[201] = 0;
   out_2899707041170613230[202] = 0;
   out_2899707041170613230[203] = 0;
   out_2899707041170613230[204] = 0;
   out_2899707041170613230[205] = 0;
   out_2899707041170613230[206] = 0;
   out_2899707041170613230[207] = 0;
   out_2899707041170613230[208] = 0;
   out_2899707041170613230[209] = 1;
   out_2899707041170613230[210] = 0;
   out_2899707041170613230[211] = 0;
   out_2899707041170613230[212] = 0;
   out_2899707041170613230[213] = 0;
   out_2899707041170613230[214] = 0;
   out_2899707041170613230[215] = 0;
   out_2899707041170613230[216] = 0;
   out_2899707041170613230[217] = 0;
   out_2899707041170613230[218] = 0;
   out_2899707041170613230[219] = 0;
   out_2899707041170613230[220] = 0;
   out_2899707041170613230[221] = 0;
   out_2899707041170613230[222] = 0;
   out_2899707041170613230[223] = 0;
   out_2899707041170613230[224] = 0;
   out_2899707041170613230[225] = 0;
   out_2899707041170613230[226] = 0;
   out_2899707041170613230[227] = 0;
   out_2899707041170613230[228] = 1;
   out_2899707041170613230[229] = 0;
   out_2899707041170613230[230] = 0;
   out_2899707041170613230[231] = 0;
   out_2899707041170613230[232] = 0;
   out_2899707041170613230[233] = 0;
   out_2899707041170613230[234] = 0;
   out_2899707041170613230[235] = 0;
   out_2899707041170613230[236] = 0;
   out_2899707041170613230[237] = 0;
   out_2899707041170613230[238] = 0;
   out_2899707041170613230[239] = 0;
   out_2899707041170613230[240] = 0;
   out_2899707041170613230[241] = 0;
   out_2899707041170613230[242] = 0;
   out_2899707041170613230[243] = 0;
   out_2899707041170613230[244] = 0;
   out_2899707041170613230[245] = 0;
   out_2899707041170613230[246] = 0;
   out_2899707041170613230[247] = 1;
   out_2899707041170613230[248] = 0;
   out_2899707041170613230[249] = 0;
   out_2899707041170613230[250] = 0;
   out_2899707041170613230[251] = 0;
   out_2899707041170613230[252] = 0;
   out_2899707041170613230[253] = 0;
   out_2899707041170613230[254] = 0;
   out_2899707041170613230[255] = 0;
   out_2899707041170613230[256] = 0;
   out_2899707041170613230[257] = 0;
   out_2899707041170613230[258] = 0;
   out_2899707041170613230[259] = 0;
   out_2899707041170613230[260] = 0;
   out_2899707041170613230[261] = 0;
   out_2899707041170613230[262] = 0;
   out_2899707041170613230[263] = 0;
   out_2899707041170613230[264] = 0;
   out_2899707041170613230[265] = 0;
   out_2899707041170613230[266] = 1;
   out_2899707041170613230[267] = 0;
   out_2899707041170613230[268] = 0;
   out_2899707041170613230[269] = 0;
   out_2899707041170613230[270] = 0;
   out_2899707041170613230[271] = 0;
   out_2899707041170613230[272] = 0;
   out_2899707041170613230[273] = 0;
   out_2899707041170613230[274] = 0;
   out_2899707041170613230[275] = 0;
   out_2899707041170613230[276] = 0;
   out_2899707041170613230[277] = 0;
   out_2899707041170613230[278] = 0;
   out_2899707041170613230[279] = 0;
   out_2899707041170613230[280] = 0;
   out_2899707041170613230[281] = 0;
   out_2899707041170613230[282] = 0;
   out_2899707041170613230[283] = 0;
   out_2899707041170613230[284] = 0;
   out_2899707041170613230[285] = 1;
   out_2899707041170613230[286] = 0;
   out_2899707041170613230[287] = 0;
   out_2899707041170613230[288] = 0;
   out_2899707041170613230[289] = 0;
   out_2899707041170613230[290] = 0;
   out_2899707041170613230[291] = 0;
   out_2899707041170613230[292] = 0;
   out_2899707041170613230[293] = 0;
   out_2899707041170613230[294] = 0;
   out_2899707041170613230[295] = 0;
   out_2899707041170613230[296] = 0;
   out_2899707041170613230[297] = 0;
   out_2899707041170613230[298] = 0;
   out_2899707041170613230[299] = 0;
   out_2899707041170613230[300] = 0;
   out_2899707041170613230[301] = 0;
   out_2899707041170613230[302] = 0;
   out_2899707041170613230[303] = 0;
   out_2899707041170613230[304] = 1;
   out_2899707041170613230[305] = 0;
   out_2899707041170613230[306] = 0;
   out_2899707041170613230[307] = 0;
   out_2899707041170613230[308] = 0;
   out_2899707041170613230[309] = 0;
   out_2899707041170613230[310] = 0;
   out_2899707041170613230[311] = 0;
   out_2899707041170613230[312] = 0;
   out_2899707041170613230[313] = 0;
   out_2899707041170613230[314] = 0;
   out_2899707041170613230[315] = 0;
   out_2899707041170613230[316] = 0;
   out_2899707041170613230[317] = 0;
   out_2899707041170613230[318] = 0;
   out_2899707041170613230[319] = 0;
   out_2899707041170613230[320] = 0;
   out_2899707041170613230[321] = 0;
   out_2899707041170613230[322] = 0;
   out_2899707041170613230[323] = 1;
}
void h_4(double *state, double *unused, double *out_359545807244198149) {
   out_359545807244198149[0] = state[6] + state[9];
   out_359545807244198149[1] = state[7] + state[10];
   out_359545807244198149[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7504276918305616595) {
   out_7504276918305616595[0] = 0;
   out_7504276918305616595[1] = 0;
   out_7504276918305616595[2] = 0;
   out_7504276918305616595[3] = 0;
   out_7504276918305616595[4] = 0;
   out_7504276918305616595[5] = 0;
   out_7504276918305616595[6] = 1;
   out_7504276918305616595[7] = 0;
   out_7504276918305616595[8] = 0;
   out_7504276918305616595[9] = 1;
   out_7504276918305616595[10] = 0;
   out_7504276918305616595[11] = 0;
   out_7504276918305616595[12] = 0;
   out_7504276918305616595[13] = 0;
   out_7504276918305616595[14] = 0;
   out_7504276918305616595[15] = 0;
   out_7504276918305616595[16] = 0;
   out_7504276918305616595[17] = 0;
   out_7504276918305616595[18] = 0;
   out_7504276918305616595[19] = 0;
   out_7504276918305616595[20] = 0;
   out_7504276918305616595[21] = 0;
   out_7504276918305616595[22] = 0;
   out_7504276918305616595[23] = 0;
   out_7504276918305616595[24] = 0;
   out_7504276918305616595[25] = 1;
   out_7504276918305616595[26] = 0;
   out_7504276918305616595[27] = 0;
   out_7504276918305616595[28] = 1;
   out_7504276918305616595[29] = 0;
   out_7504276918305616595[30] = 0;
   out_7504276918305616595[31] = 0;
   out_7504276918305616595[32] = 0;
   out_7504276918305616595[33] = 0;
   out_7504276918305616595[34] = 0;
   out_7504276918305616595[35] = 0;
   out_7504276918305616595[36] = 0;
   out_7504276918305616595[37] = 0;
   out_7504276918305616595[38] = 0;
   out_7504276918305616595[39] = 0;
   out_7504276918305616595[40] = 0;
   out_7504276918305616595[41] = 0;
   out_7504276918305616595[42] = 0;
   out_7504276918305616595[43] = 0;
   out_7504276918305616595[44] = 1;
   out_7504276918305616595[45] = 0;
   out_7504276918305616595[46] = 0;
   out_7504276918305616595[47] = 1;
   out_7504276918305616595[48] = 0;
   out_7504276918305616595[49] = 0;
   out_7504276918305616595[50] = 0;
   out_7504276918305616595[51] = 0;
   out_7504276918305616595[52] = 0;
   out_7504276918305616595[53] = 0;
}
void h_10(double *state, double *unused, double *out_1695265772759771588) {
   out_1695265772759771588[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1695265772759771588[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1695265772759771588[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6542814855781867943) {
   out_6542814855781867943[0] = 0;
   out_6542814855781867943[1] = 9.8100000000000005*cos(state[1]);
   out_6542814855781867943[2] = 0;
   out_6542814855781867943[3] = 0;
   out_6542814855781867943[4] = -state[8];
   out_6542814855781867943[5] = state[7];
   out_6542814855781867943[6] = 0;
   out_6542814855781867943[7] = state[5];
   out_6542814855781867943[8] = -state[4];
   out_6542814855781867943[9] = 0;
   out_6542814855781867943[10] = 0;
   out_6542814855781867943[11] = 0;
   out_6542814855781867943[12] = 1;
   out_6542814855781867943[13] = 0;
   out_6542814855781867943[14] = 0;
   out_6542814855781867943[15] = 1;
   out_6542814855781867943[16] = 0;
   out_6542814855781867943[17] = 0;
   out_6542814855781867943[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6542814855781867943[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6542814855781867943[20] = 0;
   out_6542814855781867943[21] = state[8];
   out_6542814855781867943[22] = 0;
   out_6542814855781867943[23] = -state[6];
   out_6542814855781867943[24] = -state[5];
   out_6542814855781867943[25] = 0;
   out_6542814855781867943[26] = state[3];
   out_6542814855781867943[27] = 0;
   out_6542814855781867943[28] = 0;
   out_6542814855781867943[29] = 0;
   out_6542814855781867943[30] = 0;
   out_6542814855781867943[31] = 1;
   out_6542814855781867943[32] = 0;
   out_6542814855781867943[33] = 0;
   out_6542814855781867943[34] = 1;
   out_6542814855781867943[35] = 0;
   out_6542814855781867943[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6542814855781867943[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6542814855781867943[38] = 0;
   out_6542814855781867943[39] = -state[7];
   out_6542814855781867943[40] = state[6];
   out_6542814855781867943[41] = 0;
   out_6542814855781867943[42] = state[4];
   out_6542814855781867943[43] = -state[3];
   out_6542814855781867943[44] = 0;
   out_6542814855781867943[45] = 0;
   out_6542814855781867943[46] = 0;
   out_6542814855781867943[47] = 0;
   out_6542814855781867943[48] = 0;
   out_6542814855781867943[49] = 0;
   out_6542814855781867943[50] = 1;
   out_6542814855781867943[51] = 0;
   out_6542814855781867943[52] = 0;
   out_6542814855781867943[53] = 1;
}
void h_13(double *state, double *unused, double *out_1001214649643327859) {
   out_1001214649643327859[0] = state[3];
   out_1001214649643327859[1] = state[4];
   out_1001214649643327859[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4292003092973283794) {
   out_4292003092973283794[0] = 0;
   out_4292003092973283794[1] = 0;
   out_4292003092973283794[2] = 0;
   out_4292003092973283794[3] = 1;
   out_4292003092973283794[4] = 0;
   out_4292003092973283794[5] = 0;
   out_4292003092973283794[6] = 0;
   out_4292003092973283794[7] = 0;
   out_4292003092973283794[8] = 0;
   out_4292003092973283794[9] = 0;
   out_4292003092973283794[10] = 0;
   out_4292003092973283794[11] = 0;
   out_4292003092973283794[12] = 0;
   out_4292003092973283794[13] = 0;
   out_4292003092973283794[14] = 0;
   out_4292003092973283794[15] = 0;
   out_4292003092973283794[16] = 0;
   out_4292003092973283794[17] = 0;
   out_4292003092973283794[18] = 0;
   out_4292003092973283794[19] = 0;
   out_4292003092973283794[20] = 0;
   out_4292003092973283794[21] = 0;
   out_4292003092973283794[22] = 1;
   out_4292003092973283794[23] = 0;
   out_4292003092973283794[24] = 0;
   out_4292003092973283794[25] = 0;
   out_4292003092973283794[26] = 0;
   out_4292003092973283794[27] = 0;
   out_4292003092973283794[28] = 0;
   out_4292003092973283794[29] = 0;
   out_4292003092973283794[30] = 0;
   out_4292003092973283794[31] = 0;
   out_4292003092973283794[32] = 0;
   out_4292003092973283794[33] = 0;
   out_4292003092973283794[34] = 0;
   out_4292003092973283794[35] = 0;
   out_4292003092973283794[36] = 0;
   out_4292003092973283794[37] = 0;
   out_4292003092973283794[38] = 0;
   out_4292003092973283794[39] = 0;
   out_4292003092973283794[40] = 0;
   out_4292003092973283794[41] = 1;
   out_4292003092973283794[42] = 0;
   out_4292003092973283794[43] = 0;
   out_4292003092973283794[44] = 0;
   out_4292003092973283794[45] = 0;
   out_4292003092973283794[46] = 0;
   out_4292003092973283794[47] = 0;
   out_4292003092973283794[48] = 0;
   out_4292003092973283794[49] = 0;
   out_4292003092973283794[50] = 0;
   out_4292003092973283794[51] = 0;
   out_4292003092973283794[52] = 0;
   out_4292003092973283794[53] = 0;
}
void h_14(double *state, double *unused, double *out_6130992286329789380) {
   out_6130992286329789380[0] = state[6];
   out_6130992286329789380[1] = state[7];
   out_6130992286329789380[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7939393444950500194) {
   out_7939393444950500194[0] = 0;
   out_7939393444950500194[1] = 0;
   out_7939393444950500194[2] = 0;
   out_7939393444950500194[3] = 0;
   out_7939393444950500194[4] = 0;
   out_7939393444950500194[5] = 0;
   out_7939393444950500194[6] = 1;
   out_7939393444950500194[7] = 0;
   out_7939393444950500194[8] = 0;
   out_7939393444950500194[9] = 0;
   out_7939393444950500194[10] = 0;
   out_7939393444950500194[11] = 0;
   out_7939393444950500194[12] = 0;
   out_7939393444950500194[13] = 0;
   out_7939393444950500194[14] = 0;
   out_7939393444950500194[15] = 0;
   out_7939393444950500194[16] = 0;
   out_7939393444950500194[17] = 0;
   out_7939393444950500194[18] = 0;
   out_7939393444950500194[19] = 0;
   out_7939393444950500194[20] = 0;
   out_7939393444950500194[21] = 0;
   out_7939393444950500194[22] = 0;
   out_7939393444950500194[23] = 0;
   out_7939393444950500194[24] = 0;
   out_7939393444950500194[25] = 1;
   out_7939393444950500194[26] = 0;
   out_7939393444950500194[27] = 0;
   out_7939393444950500194[28] = 0;
   out_7939393444950500194[29] = 0;
   out_7939393444950500194[30] = 0;
   out_7939393444950500194[31] = 0;
   out_7939393444950500194[32] = 0;
   out_7939393444950500194[33] = 0;
   out_7939393444950500194[34] = 0;
   out_7939393444950500194[35] = 0;
   out_7939393444950500194[36] = 0;
   out_7939393444950500194[37] = 0;
   out_7939393444950500194[38] = 0;
   out_7939393444950500194[39] = 0;
   out_7939393444950500194[40] = 0;
   out_7939393444950500194[41] = 0;
   out_7939393444950500194[42] = 0;
   out_7939393444950500194[43] = 0;
   out_7939393444950500194[44] = 1;
   out_7939393444950500194[45] = 0;
   out_7939393444950500194[46] = 0;
   out_7939393444950500194[47] = 0;
   out_7939393444950500194[48] = 0;
   out_7939393444950500194[49] = 0;
   out_7939393444950500194[50] = 0;
   out_7939393444950500194[51] = 0;
   out_7939393444950500194[52] = 0;
   out_7939393444950500194[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3185261032155722407) {
  err_fun(nom_x, delta_x, out_3185261032155722407);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8574306497444685668) {
  inv_err_fun(nom_x, true_x, out_8574306497444685668);
}
void pose_H_mod_fun(double *state, double *out_1656195111553657874) {
  H_mod_fun(state, out_1656195111553657874);
}
void pose_f_fun(double *state, double dt, double *out_716836862390370116) {
  f_fun(state,  dt, out_716836862390370116);
}
void pose_F_fun(double *state, double dt, double *out_2899707041170613230) {
  F_fun(state,  dt, out_2899707041170613230);
}
void pose_h_4(double *state, double *unused, double *out_359545807244198149) {
  h_4(state, unused, out_359545807244198149);
}
void pose_H_4(double *state, double *unused, double *out_7504276918305616595) {
  H_4(state, unused, out_7504276918305616595);
}
void pose_h_10(double *state, double *unused, double *out_1695265772759771588) {
  h_10(state, unused, out_1695265772759771588);
}
void pose_H_10(double *state, double *unused, double *out_6542814855781867943) {
  H_10(state, unused, out_6542814855781867943);
}
void pose_h_13(double *state, double *unused, double *out_1001214649643327859) {
  h_13(state, unused, out_1001214649643327859);
}
void pose_H_13(double *state, double *unused, double *out_4292003092973283794) {
  H_13(state, unused, out_4292003092973283794);
}
void pose_h_14(double *state, double *unused, double *out_6130992286329789380) {
  h_14(state, unused, out_6130992286329789380);
}
void pose_H_14(double *state, double *unused, double *out_7939393444950500194) {
  H_14(state, unused, out_7939393444950500194);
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
