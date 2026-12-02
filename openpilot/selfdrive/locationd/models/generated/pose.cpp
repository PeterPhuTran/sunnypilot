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
void err_fun(double *nom_x, double *delta_x, double *out_9153919351499531135) {
   out_9153919351499531135[0] = delta_x[0] + nom_x[0];
   out_9153919351499531135[1] = delta_x[1] + nom_x[1];
   out_9153919351499531135[2] = delta_x[2] + nom_x[2];
   out_9153919351499531135[3] = delta_x[3] + nom_x[3];
   out_9153919351499531135[4] = delta_x[4] + nom_x[4];
   out_9153919351499531135[5] = delta_x[5] + nom_x[5];
   out_9153919351499531135[6] = delta_x[6] + nom_x[6];
   out_9153919351499531135[7] = delta_x[7] + nom_x[7];
   out_9153919351499531135[8] = delta_x[8] + nom_x[8];
   out_9153919351499531135[9] = delta_x[9] + nom_x[9];
   out_9153919351499531135[10] = delta_x[10] + nom_x[10];
   out_9153919351499531135[11] = delta_x[11] + nom_x[11];
   out_9153919351499531135[12] = delta_x[12] + nom_x[12];
   out_9153919351499531135[13] = delta_x[13] + nom_x[13];
   out_9153919351499531135[14] = delta_x[14] + nom_x[14];
   out_9153919351499531135[15] = delta_x[15] + nom_x[15];
   out_9153919351499531135[16] = delta_x[16] + nom_x[16];
   out_9153919351499531135[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5306381016020870488) {
   out_5306381016020870488[0] = -nom_x[0] + true_x[0];
   out_5306381016020870488[1] = -nom_x[1] + true_x[1];
   out_5306381016020870488[2] = -nom_x[2] + true_x[2];
   out_5306381016020870488[3] = -nom_x[3] + true_x[3];
   out_5306381016020870488[4] = -nom_x[4] + true_x[4];
   out_5306381016020870488[5] = -nom_x[5] + true_x[5];
   out_5306381016020870488[6] = -nom_x[6] + true_x[6];
   out_5306381016020870488[7] = -nom_x[7] + true_x[7];
   out_5306381016020870488[8] = -nom_x[8] + true_x[8];
   out_5306381016020870488[9] = -nom_x[9] + true_x[9];
   out_5306381016020870488[10] = -nom_x[10] + true_x[10];
   out_5306381016020870488[11] = -nom_x[11] + true_x[11];
   out_5306381016020870488[12] = -nom_x[12] + true_x[12];
   out_5306381016020870488[13] = -nom_x[13] + true_x[13];
   out_5306381016020870488[14] = -nom_x[14] + true_x[14];
   out_5306381016020870488[15] = -nom_x[15] + true_x[15];
   out_5306381016020870488[16] = -nom_x[16] + true_x[16];
   out_5306381016020870488[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3789781355490564213) {
   out_3789781355490564213[0] = 1.0;
   out_3789781355490564213[1] = 0.0;
   out_3789781355490564213[2] = 0.0;
   out_3789781355490564213[3] = 0.0;
   out_3789781355490564213[4] = 0.0;
   out_3789781355490564213[5] = 0.0;
   out_3789781355490564213[6] = 0.0;
   out_3789781355490564213[7] = 0.0;
   out_3789781355490564213[8] = 0.0;
   out_3789781355490564213[9] = 0.0;
   out_3789781355490564213[10] = 0.0;
   out_3789781355490564213[11] = 0.0;
   out_3789781355490564213[12] = 0.0;
   out_3789781355490564213[13] = 0.0;
   out_3789781355490564213[14] = 0.0;
   out_3789781355490564213[15] = 0.0;
   out_3789781355490564213[16] = 0.0;
   out_3789781355490564213[17] = 0.0;
   out_3789781355490564213[18] = 0.0;
   out_3789781355490564213[19] = 1.0;
   out_3789781355490564213[20] = 0.0;
   out_3789781355490564213[21] = 0.0;
   out_3789781355490564213[22] = 0.0;
   out_3789781355490564213[23] = 0.0;
   out_3789781355490564213[24] = 0.0;
   out_3789781355490564213[25] = 0.0;
   out_3789781355490564213[26] = 0.0;
   out_3789781355490564213[27] = 0.0;
   out_3789781355490564213[28] = 0.0;
   out_3789781355490564213[29] = 0.0;
   out_3789781355490564213[30] = 0.0;
   out_3789781355490564213[31] = 0.0;
   out_3789781355490564213[32] = 0.0;
   out_3789781355490564213[33] = 0.0;
   out_3789781355490564213[34] = 0.0;
   out_3789781355490564213[35] = 0.0;
   out_3789781355490564213[36] = 0.0;
   out_3789781355490564213[37] = 0.0;
   out_3789781355490564213[38] = 1.0;
   out_3789781355490564213[39] = 0.0;
   out_3789781355490564213[40] = 0.0;
   out_3789781355490564213[41] = 0.0;
   out_3789781355490564213[42] = 0.0;
   out_3789781355490564213[43] = 0.0;
   out_3789781355490564213[44] = 0.0;
   out_3789781355490564213[45] = 0.0;
   out_3789781355490564213[46] = 0.0;
   out_3789781355490564213[47] = 0.0;
   out_3789781355490564213[48] = 0.0;
   out_3789781355490564213[49] = 0.0;
   out_3789781355490564213[50] = 0.0;
   out_3789781355490564213[51] = 0.0;
   out_3789781355490564213[52] = 0.0;
   out_3789781355490564213[53] = 0.0;
   out_3789781355490564213[54] = 0.0;
   out_3789781355490564213[55] = 0.0;
   out_3789781355490564213[56] = 0.0;
   out_3789781355490564213[57] = 1.0;
   out_3789781355490564213[58] = 0.0;
   out_3789781355490564213[59] = 0.0;
   out_3789781355490564213[60] = 0.0;
   out_3789781355490564213[61] = 0.0;
   out_3789781355490564213[62] = 0.0;
   out_3789781355490564213[63] = 0.0;
   out_3789781355490564213[64] = 0.0;
   out_3789781355490564213[65] = 0.0;
   out_3789781355490564213[66] = 0.0;
   out_3789781355490564213[67] = 0.0;
   out_3789781355490564213[68] = 0.0;
   out_3789781355490564213[69] = 0.0;
   out_3789781355490564213[70] = 0.0;
   out_3789781355490564213[71] = 0.0;
   out_3789781355490564213[72] = 0.0;
   out_3789781355490564213[73] = 0.0;
   out_3789781355490564213[74] = 0.0;
   out_3789781355490564213[75] = 0.0;
   out_3789781355490564213[76] = 1.0;
   out_3789781355490564213[77] = 0.0;
   out_3789781355490564213[78] = 0.0;
   out_3789781355490564213[79] = 0.0;
   out_3789781355490564213[80] = 0.0;
   out_3789781355490564213[81] = 0.0;
   out_3789781355490564213[82] = 0.0;
   out_3789781355490564213[83] = 0.0;
   out_3789781355490564213[84] = 0.0;
   out_3789781355490564213[85] = 0.0;
   out_3789781355490564213[86] = 0.0;
   out_3789781355490564213[87] = 0.0;
   out_3789781355490564213[88] = 0.0;
   out_3789781355490564213[89] = 0.0;
   out_3789781355490564213[90] = 0.0;
   out_3789781355490564213[91] = 0.0;
   out_3789781355490564213[92] = 0.0;
   out_3789781355490564213[93] = 0.0;
   out_3789781355490564213[94] = 0.0;
   out_3789781355490564213[95] = 1.0;
   out_3789781355490564213[96] = 0.0;
   out_3789781355490564213[97] = 0.0;
   out_3789781355490564213[98] = 0.0;
   out_3789781355490564213[99] = 0.0;
   out_3789781355490564213[100] = 0.0;
   out_3789781355490564213[101] = 0.0;
   out_3789781355490564213[102] = 0.0;
   out_3789781355490564213[103] = 0.0;
   out_3789781355490564213[104] = 0.0;
   out_3789781355490564213[105] = 0.0;
   out_3789781355490564213[106] = 0.0;
   out_3789781355490564213[107] = 0.0;
   out_3789781355490564213[108] = 0.0;
   out_3789781355490564213[109] = 0.0;
   out_3789781355490564213[110] = 0.0;
   out_3789781355490564213[111] = 0.0;
   out_3789781355490564213[112] = 0.0;
   out_3789781355490564213[113] = 0.0;
   out_3789781355490564213[114] = 1.0;
   out_3789781355490564213[115] = 0.0;
   out_3789781355490564213[116] = 0.0;
   out_3789781355490564213[117] = 0.0;
   out_3789781355490564213[118] = 0.0;
   out_3789781355490564213[119] = 0.0;
   out_3789781355490564213[120] = 0.0;
   out_3789781355490564213[121] = 0.0;
   out_3789781355490564213[122] = 0.0;
   out_3789781355490564213[123] = 0.0;
   out_3789781355490564213[124] = 0.0;
   out_3789781355490564213[125] = 0.0;
   out_3789781355490564213[126] = 0.0;
   out_3789781355490564213[127] = 0.0;
   out_3789781355490564213[128] = 0.0;
   out_3789781355490564213[129] = 0.0;
   out_3789781355490564213[130] = 0.0;
   out_3789781355490564213[131] = 0.0;
   out_3789781355490564213[132] = 0.0;
   out_3789781355490564213[133] = 1.0;
   out_3789781355490564213[134] = 0.0;
   out_3789781355490564213[135] = 0.0;
   out_3789781355490564213[136] = 0.0;
   out_3789781355490564213[137] = 0.0;
   out_3789781355490564213[138] = 0.0;
   out_3789781355490564213[139] = 0.0;
   out_3789781355490564213[140] = 0.0;
   out_3789781355490564213[141] = 0.0;
   out_3789781355490564213[142] = 0.0;
   out_3789781355490564213[143] = 0.0;
   out_3789781355490564213[144] = 0.0;
   out_3789781355490564213[145] = 0.0;
   out_3789781355490564213[146] = 0.0;
   out_3789781355490564213[147] = 0.0;
   out_3789781355490564213[148] = 0.0;
   out_3789781355490564213[149] = 0.0;
   out_3789781355490564213[150] = 0.0;
   out_3789781355490564213[151] = 0.0;
   out_3789781355490564213[152] = 1.0;
   out_3789781355490564213[153] = 0.0;
   out_3789781355490564213[154] = 0.0;
   out_3789781355490564213[155] = 0.0;
   out_3789781355490564213[156] = 0.0;
   out_3789781355490564213[157] = 0.0;
   out_3789781355490564213[158] = 0.0;
   out_3789781355490564213[159] = 0.0;
   out_3789781355490564213[160] = 0.0;
   out_3789781355490564213[161] = 0.0;
   out_3789781355490564213[162] = 0.0;
   out_3789781355490564213[163] = 0.0;
   out_3789781355490564213[164] = 0.0;
   out_3789781355490564213[165] = 0.0;
   out_3789781355490564213[166] = 0.0;
   out_3789781355490564213[167] = 0.0;
   out_3789781355490564213[168] = 0.0;
   out_3789781355490564213[169] = 0.0;
   out_3789781355490564213[170] = 0.0;
   out_3789781355490564213[171] = 1.0;
   out_3789781355490564213[172] = 0.0;
   out_3789781355490564213[173] = 0.0;
   out_3789781355490564213[174] = 0.0;
   out_3789781355490564213[175] = 0.0;
   out_3789781355490564213[176] = 0.0;
   out_3789781355490564213[177] = 0.0;
   out_3789781355490564213[178] = 0.0;
   out_3789781355490564213[179] = 0.0;
   out_3789781355490564213[180] = 0.0;
   out_3789781355490564213[181] = 0.0;
   out_3789781355490564213[182] = 0.0;
   out_3789781355490564213[183] = 0.0;
   out_3789781355490564213[184] = 0.0;
   out_3789781355490564213[185] = 0.0;
   out_3789781355490564213[186] = 0.0;
   out_3789781355490564213[187] = 0.0;
   out_3789781355490564213[188] = 0.0;
   out_3789781355490564213[189] = 0.0;
   out_3789781355490564213[190] = 1.0;
   out_3789781355490564213[191] = 0.0;
   out_3789781355490564213[192] = 0.0;
   out_3789781355490564213[193] = 0.0;
   out_3789781355490564213[194] = 0.0;
   out_3789781355490564213[195] = 0.0;
   out_3789781355490564213[196] = 0.0;
   out_3789781355490564213[197] = 0.0;
   out_3789781355490564213[198] = 0.0;
   out_3789781355490564213[199] = 0.0;
   out_3789781355490564213[200] = 0.0;
   out_3789781355490564213[201] = 0.0;
   out_3789781355490564213[202] = 0.0;
   out_3789781355490564213[203] = 0.0;
   out_3789781355490564213[204] = 0.0;
   out_3789781355490564213[205] = 0.0;
   out_3789781355490564213[206] = 0.0;
   out_3789781355490564213[207] = 0.0;
   out_3789781355490564213[208] = 0.0;
   out_3789781355490564213[209] = 1.0;
   out_3789781355490564213[210] = 0.0;
   out_3789781355490564213[211] = 0.0;
   out_3789781355490564213[212] = 0.0;
   out_3789781355490564213[213] = 0.0;
   out_3789781355490564213[214] = 0.0;
   out_3789781355490564213[215] = 0.0;
   out_3789781355490564213[216] = 0.0;
   out_3789781355490564213[217] = 0.0;
   out_3789781355490564213[218] = 0.0;
   out_3789781355490564213[219] = 0.0;
   out_3789781355490564213[220] = 0.0;
   out_3789781355490564213[221] = 0.0;
   out_3789781355490564213[222] = 0.0;
   out_3789781355490564213[223] = 0.0;
   out_3789781355490564213[224] = 0.0;
   out_3789781355490564213[225] = 0.0;
   out_3789781355490564213[226] = 0.0;
   out_3789781355490564213[227] = 0.0;
   out_3789781355490564213[228] = 1.0;
   out_3789781355490564213[229] = 0.0;
   out_3789781355490564213[230] = 0.0;
   out_3789781355490564213[231] = 0.0;
   out_3789781355490564213[232] = 0.0;
   out_3789781355490564213[233] = 0.0;
   out_3789781355490564213[234] = 0.0;
   out_3789781355490564213[235] = 0.0;
   out_3789781355490564213[236] = 0.0;
   out_3789781355490564213[237] = 0.0;
   out_3789781355490564213[238] = 0.0;
   out_3789781355490564213[239] = 0.0;
   out_3789781355490564213[240] = 0.0;
   out_3789781355490564213[241] = 0.0;
   out_3789781355490564213[242] = 0.0;
   out_3789781355490564213[243] = 0.0;
   out_3789781355490564213[244] = 0.0;
   out_3789781355490564213[245] = 0.0;
   out_3789781355490564213[246] = 0.0;
   out_3789781355490564213[247] = 1.0;
   out_3789781355490564213[248] = 0.0;
   out_3789781355490564213[249] = 0.0;
   out_3789781355490564213[250] = 0.0;
   out_3789781355490564213[251] = 0.0;
   out_3789781355490564213[252] = 0.0;
   out_3789781355490564213[253] = 0.0;
   out_3789781355490564213[254] = 0.0;
   out_3789781355490564213[255] = 0.0;
   out_3789781355490564213[256] = 0.0;
   out_3789781355490564213[257] = 0.0;
   out_3789781355490564213[258] = 0.0;
   out_3789781355490564213[259] = 0.0;
   out_3789781355490564213[260] = 0.0;
   out_3789781355490564213[261] = 0.0;
   out_3789781355490564213[262] = 0.0;
   out_3789781355490564213[263] = 0.0;
   out_3789781355490564213[264] = 0.0;
   out_3789781355490564213[265] = 0.0;
   out_3789781355490564213[266] = 1.0;
   out_3789781355490564213[267] = 0.0;
   out_3789781355490564213[268] = 0.0;
   out_3789781355490564213[269] = 0.0;
   out_3789781355490564213[270] = 0.0;
   out_3789781355490564213[271] = 0.0;
   out_3789781355490564213[272] = 0.0;
   out_3789781355490564213[273] = 0.0;
   out_3789781355490564213[274] = 0.0;
   out_3789781355490564213[275] = 0.0;
   out_3789781355490564213[276] = 0.0;
   out_3789781355490564213[277] = 0.0;
   out_3789781355490564213[278] = 0.0;
   out_3789781355490564213[279] = 0.0;
   out_3789781355490564213[280] = 0.0;
   out_3789781355490564213[281] = 0.0;
   out_3789781355490564213[282] = 0.0;
   out_3789781355490564213[283] = 0.0;
   out_3789781355490564213[284] = 0.0;
   out_3789781355490564213[285] = 1.0;
   out_3789781355490564213[286] = 0.0;
   out_3789781355490564213[287] = 0.0;
   out_3789781355490564213[288] = 0.0;
   out_3789781355490564213[289] = 0.0;
   out_3789781355490564213[290] = 0.0;
   out_3789781355490564213[291] = 0.0;
   out_3789781355490564213[292] = 0.0;
   out_3789781355490564213[293] = 0.0;
   out_3789781355490564213[294] = 0.0;
   out_3789781355490564213[295] = 0.0;
   out_3789781355490564213[296] = 0.0;
   out_3789781355490564213[297] = 0.0;
   out_3789781355490564213[298] = 0.0;
   out_3789781355490564213[299] = 0.0;
   out_3789781355490564213[300] = 0.0;
   out_3789781355490564213[301] = 0.0;
   out_3789781355490564213[302] = 0.0;
   out_3789781355490564213[303] = 0.0;
   out_3789781355490564213[304] = 1.0;
   out_3789781355490564213[305] = 0.0;
   out_3789781355490564213[306] = 0.0;
   out_3789781355490564213[307] = 0.0;
   out_3789781355490564213[308] = 0.0;
   out_3789781355490564213[309] = 0.0;
   out_3789781355490564213[310] = 0.0;
   out_3789781355490564213[311] = 0.0;
   out_3789781355490564213[312] = 0.0;
   out_3789781355490564213[313] = 0.0;
   out_3789781355490564213[314] = 0.0;
   out_3789781355490564213[315] = 0.0;
   out_3789781355490564213[316] = 0.0;
   out_3789781355490564213[317] = 0.0;
   out_3789781355490564213[318] = 0.0;
   out_3789781355490564213[319] = 0.0;
   out_3789781355490564213[320] = 0.0;
   out_3789781355490564213[321] = 0.0;
   out_3789781355490564213[322] = 0.0;
   out_3789781355490564213[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4467135311308108676) {
   out_4467135311308108676[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4467135311308108676[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4467135311308108676[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4467135311308108676[3] = dt*state[12] + state[3];
   out_4467135311308108676[4] = dt*state[13] + state[4];
   out_4467135311308108676[5] = dt*state[14] + state[5];
   out_4467135311308108676[6] = state[6];
   out_4467135311308108676[7] = state[7];
   out_4467135311308108676[8] = state[8];
   out_4467135311308108676[9] = state[9];
   out_4467135311308108676[10] = state[10];
   out_4467135311308108676[11] = state[11];
   out_4467135311308108676[12] = state[12];
   out_4467135311308108676[13] = state[13];
   out_4467135311308108676[14] = state[14];
   out_4467135311308108676[15] = state[15];
   out_4467135311308108676[16] = state[16];
   out_4467135311308108676[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2941405120533565581) {
   out_2941405120533565581[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2941405120533565581[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2941405120533565581[2] = 0;
   out_2941405120533565581[3] = 0;
   out_2941405120533565581[4] = 0;
   out_2941405120533565581[5] = 0;
   out_2941405120533565581[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2941405120533565581[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2941405120533565581[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2941405120533565581[9] = 0;
   out_2941405120533565581[10] = 0;
   out_2941405120533565581[11] = 0;
   out_2941405120533565581[12] = 0;
   out_2941405120533565581[13] = 0;
   out_2941405120533565581[14] = 0;
   out_2941405120533565581[15] = 0;
   out_2941405120533565581[16] = 0;
   out_2941405120533565581[17] = 0;
   out_2941405120533565581[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2941405120533565581[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2941405120533565581[20] = 0;
   out_2941405120533565581[21] = 0;
   out_2941405120533565581[22] = 0;
   out_2941405120533565581[23] = 0;
   out_2941405120533565581[24] = 0;
   out_2941405120533565581[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2941405120533565581[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2941405120533565581[27] = 0;
   out_2941405120533565581[28] = 0;
   out_2941405120533565581[29] = 0;
   out_2941405120533565581[30] = 0;
   out_2941405120533565581[31] = 0;
   out_2941405120533565581[32] = 0;
   out_2941405120533565581[33] = 0;
   out_2941405120533565581[34] = 0;
   out_2941405120533565581[35] = 0;
   out_2941405120533565581[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2941405120533565581[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2941405120533565581[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2941405120533565581[39] = 0;
   out_2941405120533565581[40] = 0;
   out_2941405120533565581[41] = 0;
   out_2941405120533565581[42] = 0;
   out_2941405120533565581[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2941405120533565581[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2941405120533565581[45] = 0;
   out_2941405120533565581[46] = 0;
   out_2941405120533565581[47] = 0;
   out_2941405120533565581[48] = 0;
   out_2941405120533565581[49] = 0;
   out_2941405120533565581[50] = 0;
   out_2941405120533565581[51] = 0;
   out_2941405120533565581[52] = 0;
   out_2941405120533565581[53] = 0;
   out_2941405120533565581[54] = 0;
   out_2941405120533565581[55] = 0;
   out_2941405120533565581[56] = 0;
   out_2941405120533565581[57] = 1;
   out_2941405120533565581[58] = 0;
   out_2941405120533565581[59] = 0;
   out_2941405120533565581[60] = 0;
   out_2941405120533565581[61] = 0;
   out_2941405120533565581[62] = 0;
   out_2941405120533565581[63] = 0;
   out_2941405120533565581[64] = 0;
   out_2941405120533565581[65] = 0;
   out_2941405120533565581[66] = dt;
   out_2941405120533565581[67] = 0;
   out_2941405120533565581[68] = 0;
   out_2941405120533565581[69] = 0;
   out_2941405120533565581[70] = 0;
   out_2941405120533565581[71] = 0;
   out_2941405120533565581[72] = 0;
   out_2941405120533565581[73] = 0;
   out_2941405120533565581[74] = 0;
   out_2941405120533565581[75] = 0;
   out_2941405120533565581[76] = 1;
   out_2941405120533565581[77] = 0;
   out_2941405120533565581[78] = 0;
   out_2941405120533565581[79] = 0;
   out_2941405120533565581[80] = 0;
   out_2941405120533565581[81] = 0;
   out_2941405120533565581[82] = 0;
   out_2941405120533565581[83] = 0;
   out_2941405120533565581[84] = 0;
   out_2941405120533565581[85] = dt;
   out_2941405120533565581[86] = 0;
   out_2941405120533565581[87] = 0;
   out_2941405120533565581[88] = 0;
   out_2941405120533565581[89] = 0;
   out_2941405120533565581[90] = 0;
   out_2941405120533565581[91] = 0;
   out_2941405120533565581[92] = 0;
   out_2941405120533565581[93] = 0;
   out_2941405120533565581[94] = 0;
   out_2941405120533565581[95] = 1;
   out_2941405120533565581[96] = 0;
   out_2941405120533565581[97] = 0;
   out_2941405120533565581[98] = 0;
   out_2941405120533565581[99] = 0;
   out_2941405120533565581[100] = 0;
   out_2941405120533565581[101] = 0;
   out_2941405120533565581[102] = 0;
   out_2941405120533565581[103] = 0;
   out_2941405120533565581[104] = dt;
   out_2941405120533565581[105] = 0;
   out_2941405120533565581[106] = 0;
   out_2941405120533565581[107] = 0;
   out_2941405120533565581[108] = 0;
   out_2941405120533565581[109] = 0;
   out_2941405120533565581[110] = 0;
   out_2941405120533565581[111] = 0;
   out_2941405120533565581[112] = 0;
   out_2941405120533565581[113] = 0;
   out_2941405120533565581[114] = 1;
   out_2941405120533565581[115] = 0;
   out_2941405120533565581[116] = 0;
   out_2941405120533565581[117] = 0;
   out_2941405120533565581[118] = 0;
   out_2941405120533565581[119] = 0;
   out_2941405120533565581[120] = 0;
   out_2941405120533565581[121] = 0;
   out_2941405120533565581[122] = 0;
   out_2941405120533565581[123] = 0;
   out_2941405120533565581[124] = 0;
   out_2941405120533565581[125] = 0;
   out_2941405120533565581[126] = 0;
   out_2941405120533565581[127] = 0;
   out_2941405120533565581[128] = 0;
   out_2941405120533565581[129] = 0;
   out_2941405120533565581[130] = 0;
   out_2941405120533565581[131] = 0;
   out_2941405120533565581[132] = 0;
   out_2941405120533565581[133] = 1;
   out_2941405120533565581[134] = 0;
   out_2941405120533565581[135] = 0;
   out_2941405120533565581[136] = 0;
   out_2941405120533565581[137] = 0;
   out_2941405120533565581[138] = 0;
   out_2941405120533565581[139] = 0;
   out_2941405120533565581[140] = 0;
   out_2941405120533565581[141] = 0;
   out_2941405120533565581[142] = 0;
   out_2941405120533565581[143] = 0;
   out_2941405120533565581[144] = 0;
   out_2941405120533565581[145] = 0;
   out_2941405120533565581[146] = 0;
   out_2941405120533565581[147] = 0;
   out_2941405120533565581[148] = 0;
   out_2941405120533565581[149] = 0;
   out_2941405120533565581[150] = 0;
   out_2941405120533565581[151] = 0;
   out_2941405120533565581[152] = 1;
   out_2941405120533565581[153] = 0;
   out_2941405120533565581[154] = 0;
   out_2941405120533565581[155] = 0;
   out_2941405120533565581[156] = 0;
   out_2941405120533565581[157] = 0;
   out_2941405120533565581[158] = 0;
   out_2941405120533565581[159] = 0;
   out_2941405120533565581[160] = 0;
   out_2941405120533565581[161] = 0;
   out_2941405120533565581[162] = 0;
   out_2941405120533565581[163] = 0;
   out_2941405120533565581[164] = 0;
   out_2941405120533565581[165] = 0;
   out_2941405120533565581[166] = 0;
   out_2941405120533565581[167] = 0;
   out_2941405120533565581[168] = 0;
   out_2941405120533565581[169] = 0;
   out_2941405120533565581[170] = 0;
   out_2941405120533565581[171] = 1;
   out_2941405120533565581[172] = 0;
   out_2941405120533565581[173] = 0;
   out_2941405120533565581[174] = 0;
   out_2941405120533565581[175] = 0;
   out_2941405120533565581[176] = 0;
   out_2941405120533565581[177] = 0;
   out_2941405120533565581[178] = 0;
   out_2941405120533565581[179] = 0;
   out_2941405120533565581[180] = 0;
   out_2941405120533565581[181] = 0;
   out_2941405120533565581[182] = 0;
   out_2941405120533565581[183] = 0;
   out_2941405120533565581[184] = 0;
   out_2941405120533565581[185] = 0;
   out_2941405120533565581[186] = 0;
   out_2941405120533565581[187] = 0;
   out_2941405120533565581[188] = 0;
   out_2941405120533565581[189] = 0;
   out_2941405120533565581[190] = 1;
   out_2941405120533565581[191] = 0;
   out_2941405120533565581[192] = 0;
   out_2941405120533565581[193] = 0;
   out_2941405120533565581[194] = 0;
   out_2941405120533565581[195] = 0;
   out_2941405120533565581[196] = 0;
   out_2941405120533565581[197] = 0;
   out_2941405120533565581[198] = 0;
   out_2941405120533565581[199] = 0;
   out_2941405120533565581[200] = 0;
   out_2941405120533565581[201] = 0;
   out_2941405120533565581[202] = 0;
   out_2941405120533565581[203] = 0;
   out_2941405120533565581[204] = 0;
   out_2941405120533565581[205] = 0;
   out_2941405120533565581[206] = 0;
   out_2941405120533565581[207] = 0;
   out_2941405120533565581[208] = 0;
   out_2941405120533565581[209] = 1;
   out_2941405120533565581[210] = 0;
   out_2941405120533565581[211] = 0;
   out_2941405120533565581[212] = 0;
   out_2941405120533565581[213] = 0;
   out_2941405120533565581[214] = 0;
   out_2941405120533565581[215] = 0;
   out_2941405120533565581[216] = 0;
   out_2941405120533565581[217] = 0;
   out_2941405120533565581[218] = 0;
   out_2941405120533565581[219] = 0;
   out_2941405120533565581[220] = 0;
   out_2941405120533565581[221] = 0;
   out_2941405120533565581[222] = 0;
   out_2941405120533565581[223] = 0;
   out_2941405120533565581[224] = 0;
   out_2941405120533565581[225] = 0;
   out_2941405120533565581[226] = 0;
   out_2941405120533565581[227] = 0;
   out_2941405120533565581[228] = 1;
   out_2941405120533565581[229] = 0;
   out_2941405120533565581[230] = 0;
   out_2941405120533565581[231] = 0;
   out_2941405120533565581[232] = 0;
   out_2941405120533565581[233] = 0;
   out_2941405120533565581[234] = 0;
   out_2941405120533565581[235] = 0;
   out_2941405120533565581[236] = 0;
   out_2941405120533565581[237] = 0;
   out_2941405120533565581[238] = 0;
   out_2941405120533565581[239] = 0;
   out_2941405120533565581[240] = 0;
   out_2941405120533565581[241] = 0;
   out_2941405120533565581[242] = 0;
   out_2941405120533565581[243] = 0;
   out_2941405120533565581[244] = 0;
   out_2941405120533565581[245] = 0;
   out_2941405120533565581[246] = 0;
   out_2941405120533565581[247] = 1;
   out_2941405120533565581[248] = 0;
   out_2941405120533565581[249] = 0;
   out_2941405120533565581[250] = 0;
   out_2941405120533565581[251] = 0;
   out_2941405120533565581[252] = 0;
   out_2941405120533565581[253] = 0;
   out_2941405120533565581[254] = 0;
   out_2941405120533565581[255] = 0;
   out_2941405120533565581[256] = 0;
   out_2941405120533565581[257] = 0;
   out_2941405120533565581[258] = 0;
   out_2941405120533565581[259] = 0;
   out_2941405120533565581[260] = 0;
   out_2941405120533565581[261] = 0;
   out_2941405120533565581[262] = 0;
   out_2941405120533565581[263] = 0;
   out_2941405120533565581[264] = 0;
   out_2941405120533565581[265] = 0;
   out_2941405120533565581[266] = 1;
   out_2941405120533565581[267] = 0;
   out_2941405120533565581[268] = 0;
   out_2941405120533565581[269] = 0;
   out_2941405120533565581[270] = 0;
   out_2941405120533565581[271] = 0;
   out_2941405120533565581[272] = 0;
   out_2941405120533565581[273] = 0;
   out_2941405120533565581[274] = 0;
   out_2941405120533565581[275] = 0;
   out_2941405120533565581[276] = 0;
   out_2941405120533565581[277] = 0;
   out_2941405120533565581[278] = 0;
   out_2941405120533565581[279] = 0;
   out_2941405120533565581[280] = 0;
   out_2941405120533565581[281] = 0;
   out_2941405120533565581[282] = 0;
   out_2941405120533565581[283] = 0;
   out_2941405120533565581[284] = 0;
   out_2941405120533565581[285] = 1;
   out_2941405120533565581[286] = 0;
   out_2941405120533565581[287] = 0;
   out_2941405120533565581[288] = 0;
   out_2941405120533565581[289] = 0;
   out_2941405120533565581[290] = 0;
   out_2941405120533565581[291] = 0;
   out_2941405120533565581[292] = 0;
   out_2941405120533565581[293] = 0;
   out_2941405120533565581[294] = 0;
   out_2941405120533565581[295] = 0;
   out_2941405120533565581[296] = 0;
   out_2941405120533565581[297] = 0;
   out_2941405120533565581[298] = 0;
   out_2941405120533565581[299] = 0;
   out_2941405120533565581[300] = 0;
   out_2941405120533565581[301] = 0;
   out_2941405120533565581[302] = 0;
   out_2941405120533565581[303] = 0;
   out_2941405120533565581[304] = 1;
   out_2941405120533565581[305] = 0;
   out_2941405120533565581[306] = 0;
   out_2941405120533565581[307] = 0;
   out_2941405120533565581[308] = 0;
   out_2941405120533565581[309] = 0;
   out_2941405120533565581[310] = 0;
   out_2941405120533565581[311] = 0;
   out_2941405120533565581[312] = 0;
   out_2941405120533565581[313] = 0;
   out_2941405120533565581[314] = 0;
   out_2941405120533565581[315] = 0;
   out_2941405120533565581[316] = 0;
   out_2941405120533565581[317] = 0;
   out_2941405120533565581[318] = 0;
   out_2941405120533565581[319] = 0;
   out_2941405120533565581[320] = 0;
   out_2941405120533565581[321] = 0;
   out_2941405120533565581[322] = 0;
   out_2941405120533565581[323] = 1;
}
void h_4(double *state, double *unused, double *out_6424463489356898874) {
   out_6424463489356898874[0] = state[6] + state[9];
   out_6424463489356898874[1] = state[7] + state[10];
   out_6424463489356898874[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7064003434281513466) {
   out_7064003434281513466[0] = 0;
   out_7064003434281513466[1] = 0;
   out_7064003434281513466[2] = 0;
   out_7064003434281513466[3] = 0;
   out_7064003434281513466[4] = 0;
   out_7064003434281513466[5] = 0;
   out_7064003434281513466[6] = 1;
   out_7064003434281513466[7] = 0;
   out_7064003434281513466[8] = 0;
   out_7064003434281513466[9] = 1;
   out_7064003434281513466[10] = 0;
   out_7064003434281513466[11] = 0;
   out_7064003434281513466[12] = 0;
   out_7064003434281513466[13] = 0;
   out_7064003434281513466[14] = 0;
   out_7064003434281513466[15] = 0;
   out_7064003434281513466[16] = 0;
   out_7064003434281513466[17] = 0;
   out_7064003434281513466[18] = 0;
   out_7064003434281513466[19] = 0;
   out_7064003434281513466[20] = 0;
   out_7064003434281513466[21] = 0;
   out_7064003434281513466[22] = 0;
   out_7064003434281513466[23] = 0;
   out_7064003434281513466[24] = 0;
   out_7064003434281513466[25] = 1;
   out_7064003434281513466[26] = 0;
   out_7064003434281513466[27] = 0;
   out_7064003434281513466[28] = 1;
   out_7064003434281513466[29] = 0;
   out_7064003434281513466[30] = 0;
   out_7064003434281513466[31] = 0;
   out_7064003434281513466[32] = 0;
   out_7064003434281513466[33] = 0;
   out_7064003434281513466[34] = 0;
   out_7064003434281513466[35] = 0;
   out_7064003434281513466[36] = 0;
   out_7064003434281513466[37] = 0;
   out_7064003434281513466[38] = 0;
   out_7064003434281513466[39] = 0;
   out_7064003434281513466[40] = 0;
   out_7064003434281513466[41] = 0;
   out_7064003434281513466[42] = 0;
   out_7064003434281513466[43] = 0;
   out_7064003434281513466[44] = 1;
   out_7064003434281513466[45] = 0;
   out_7064003434281513466[46] = 0;
   out_7064003434281513466[47] = 1;
   out_7064003434281513466[48] = 0;
   out_7064003434281513466[49] = 0;
   out_7064003434281513466[50] = 0;
   out_7064003434281513466[51] = 0;
   out_7064003434281513466[52] = 0;
   out_7064003434281513466[53] = 0;
}
void h_10(double *state, double *unused, double *out_7137987518101723128) {
   out_7137987518101723128[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7137987518101723128[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7137987518101723128[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5555918392643788117) {
   out_5555918392643788117[0] = 0;
   out_5555918392643788117[1] = 9.8100000000000005*cos(state[1]);
   out_5555918392643788117[2] = 0;
   out_5555918392643788117[3] = 0;
   out_5555918392643788117[4] = -state[8];
   out_5555918392643788117[5] = state[7];
   out_5555918392643788117[6] = 0;
   out_5555918392643788117[7] = state[5];
   out_5555918392643788117[8] = -state[4];
   out_5555918392643788117[9] = 0;
   out_5555918392643788117[10] = 0;
   out_5555918392643788117[11] = 0;
   out_5555918392643788117[12] = 1;
   out_5555918392643788117[13] = 0;
   out_5555918392643788117[14] = 0;
   out_5555918392643788117[15] = 1;
   out_5555918392643788117[16] = 0;
   out_5555918392643788117[17] = 0;
   out_5555918392643788117[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5555918392643788117[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5555918392643788117[20] = 0;
   out_5555918392643788117[21] = state[8];
   out_5555918392643788117[22] = 0;
   out_5555918392643788117[23] = -state[6];
   out_5555918392643788117[24] = -state[5];
   out_5555918392643788117[25] = 0;
   out_5555918392643788117[26] = state[3];
   out_5555918392643788117[27] = 0;
   out_5555918392643788117[28] = 0;
   out_5555918392643788117[29] = 0;
   out_5555918392643788117[30] = 0;
   out_5555918392643788117[31] = 1;
   out_5555918392643788117[32] = 0;
   out_5555918392643788117[33] = 0;
   out_5555918392643788117[34] = 1;
   out_5555918392643788117[35] = 0;
   out_5555918392643788117[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5555918392643788117[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5555918392643788117[38] = 0;
   out_5555918392643788117[39] = -state[7];
   out_5555918392643788117[40] = state[6];
   out_5555918392643788117[41] = 0;
   out_5555918392643788117[42] = state[4];
   out_5555918392643788117[43] = -state[3];
   out_5555918392643788117[44] = 0;
   out_5555918392643788117[45] = 0;
   out_5555918392643788117[46] = 0;
   out_5555918392643788117[47] = 0;
   out_5555918392643788117[48] = 0;
   out_5555918392643788117[49] = 0;
   out_5555918392643788117[50] = 1;
   out_5555918392643788117[51] = 0;
   out_5555918392643788117[52] = 0;
   out_5555918392643788117[53] = 1;
}
void h_13(double *state, double *unused, double *out_1786864274228284110) {
   out_1786864274228284110[0] = state[3];
   out_1786864274228284110[1] = state[4];
   out_1786864274228284110[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3851729608949180665) {
   out_3851729608949180665[0] = 0;
   out_3851729608949180665[1] = 0;
   out_3851729608949180665[2] = 0;
   out_3851729608949180665[3] = 1;
   out_3851729608949180665[4] = 0;
   out_3851729608949180665[5] = 0;
   out_3851729608949180665[6] = 0;
   out_3851729608949180665[7] = 0;
   out_3851729608949180665[8] = 0;
   out_3851729608949180665[9] = 0;
   out_3851729608949180665[10] = 0;
   out_3851729608949180665[11] = 0;
   out_3851729608949180665[12] = 0;
   out_3851729608949180665[13] = 0;
   out_3851729608949180665[14] = 0;
   out_3851729608949180665[15] = 0;
   out_3851729608949180665[16] = 0;
   out_3851729608949180665[17] = 0;
   out_3851729608949180665[18] = 0;
   out_3851729608949180665[19] = 0;
   out_3851729608949180665[20] = 0;
   out_3851729608949180665[21] = 0;
   out_3851729608949180665[22] = 1;
   out_3851729608949180665[23] = 0;
   out_3851729608949180665[24] = 0;
   out_3851729608949180665[25] = 0;
   out_3851729608949180665[26] = 0;
   out_3851729608949180665[27] = 0;
   out_3851729608949180665[28] = 0;
   out_3851729608949180665[29] = 0;
   out_3851729608949180665[30] = 0;
   out_3851729608949180665[31] = 0;
   out_3851729608949180665[32] = 0;
   out_3851729608949180665[33] = 0;
   out_3851729608949180665[34] = 0;
   out_3851729608949180665[35] = 0;
   out_3851729608949180665[36] = 0;
   out_3851729608949180665[37] = 0;
   out_3851729608949180665[38] = 0;
   out_3851729608949180665[39] = 0;
   out_3851729608949180665[40] = 0;
   out_3851729608949180665[41] = 1;
   out_3851729608949180665[42] = 0;
   out_3851729608949180665[43] = 0;
   out_3851729608949180665[44] = 0;
   out_3851729608949180665[45] = 0;
   out_3851729608949180665[46] = 0;
   out_3851729608949180665[47] = 0;
   out_3851729608949180665[48] = 0;
   out_3851729608949180665[49] = 0;
   out_3851729608949180665[50] = 0;
   out_3851729608949180665[51] = 0;
   out_3851729608949180665[52] = 0;
   out_3851729608949180665[53] = 0;
}
void h_14(double *state, double *unused, double *out_6748748927084533287) {
   out_6748748927084533287[0] = state[6];
   out_6748748927084533287[1] = state[7];
   out_6748748927084533287[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3100762577942028937) {
   out_3100762577942028937[0] = 0;
   out_3100762577942028937[1] = 0;
   out_3100762577942028937[2] = 0;
   out_3100762577942028937[3] = 0;
   out_3100762577942028937[4] = 0;
   out_3100762577942028937[5] = 0;
   out_3100762577942028937[6] = 1;
   out_3100762577942028937[7] = 0;
   out_3100762577942028937[8] = 0;
   out_3100762577942028937[9] = 0;
   out_3100762577942028937[10] = 0;
   out_3100762577942028937[11] = 0;
   out_3100762577942028937[12] = 0;
   out_3100762577942028937[13] = 0;
   out_3100762577942028937[14] = 0;
   out_3100762577942028937[15] = 0;
   out_3100762577942028937[16] = 0;
   out_3100762577942028937[17] = 0;
   out_3100762577942028937[18] = 0;
   out_3100762577942028937[19] = 0;
   out_3100762577942028937[20] = 0;
   out_3100762577942028937[21] = 0;
   out_3100762577942028937[22] = 0;
   out_3100762577942028937[23] = 0;
   out_3100762577942028937[24] = 0;
   out_3100762577942028937[25] = 1;
   out_3100762577942028937[26] = 0;
   out_3100762577942028937[27] = 0;
   out_3100762577942028937[28] = 0;
   out_3100762577942028937[29] = 0;
   out_3100762577942028937[30] = 0;
   out_3100762577942028937[31] = 0;
   out_3100762577942028937[32] = 0;
   out_3100762577942028937[33] = 0;
   out_3100762577942028937[34] = 0;
   out_3100762577942028937[35] = 0;
   out_3100762577942028937[36] = 0;
   out_3100762577942028937[37] = 0;
   out_3100762577942028937[38] = 0;
   out_3100762577942028937[39] = 0;
   out_3100762577942028937[40] = 0;
   out_3100762577942028937[41] = 0;
   out_3100762577942028937[42] = 0;
   out_3100762577942028937[43] = 0;
   out_3100762577942028937[44] = 1;
   out_3100762577942028937[45] = 0;
   out_3100762577942028937[46] = 0;
   out_3100762577942028937[47] = 0;
   out_3100762577942028937[48] = 0;
   out_3100762577942028937[49] = 0;
   out_3100762577942028937[50] = 0;
   out_3100762577942028937[51] = 0;
   out_3100762577942028937[52] = 0;
   out_3100762577942028937[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_9153919351499531135) {
  err_fun(nom_x, delta_x, out_9153919351499531135);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5306381016020870488) {
  inv_err_fun(nom_x, true_x, out_5306381016020870488);
}
void pose_H_mod_fun(double *state, double *out_3789781355490564213) {
  H_mod_fun(state, out_3789781355490564213);
}
void pose_f_fun(double *state, double dt, double *out_4467135311308108676) {
  f_fun(state,  dt, out_4467135311308108676);
}
void pose_F_fun(double *state, double dt, double *out_2941405120533565581) {
  F_fun(state,  dt, out_2941405120533565581);
}
void pose_h_4(double *state, double *unused, double *out_6424463489356898874) {
  h_4(state, unused, out_6424463489356898874);
}
void pose_H_4(double *state, double *unused, double *out_7064003434281513466) {
  H_4(state, unused, out_7064003434281513466);
}
void pose_h_10(double *state, double *unused, double *out_7137987518101723128) {
  h_10(state, unused, out_7137987518101723128);
}
void pose_H_10(double *state, double *unused, double *out_5555918392643788117) {
  H_10(state, unused, out_5555918392643788117);
}
void pose_h_13(double *state, double *unused, double *out_1786864274228284110) {
  h_13(state, unused, out_1786864274228284110);
}
void pose_H_13(double *state, double *unused, double *out_3851729608949180665) {
  H_13(state, unused, out_3851729608949180665);
}
void pose_h_14(double *state, double *unused, double *out_6748748927084533287) {
  h_14(state, unused, out_6748748927084533287);
}
void pose_H_14(double *state, double *unused, double *out_3100762577942028937) {
  H_14(state, unused, out_3100762577942028937);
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
