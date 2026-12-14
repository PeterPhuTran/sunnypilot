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
void err_fun(double *nom_x, double *delta_x, double *out_2518049210845615374) {
   out_2518049210845615374[0] = delta_x[0] + nom_x[0];
   out_2518049210845615374[1] = delta_x[1] + nom_x[1];
   out_2518049210845615374[2] = delta_x[2] + nom_x[2];
   out_2518049210845615374[3] = delta_x[3] + nom_x[3];
   out_2518049210845615374[4] = delta_x[4] + nom_x[4];
   out_2518049210845615374[5] = delta_x[5] + nom_x[5];
   out_2518049210845615374[6] = delta_x[6] + nom_x[6];
   out_2518049210845615374[7] = delta_x[7] + nom_x[7];
   out_2518049210845615374[8] = delta_x[8] + nom_x[8];
   out_2518049210845615374[9] = delta_x[9] + nom_x[9];
   out_2518049210845615374[10] = delta_x[10] + nom_x[10];
   out_2518049210845615374[11] = delta_x[11] + nom_x[11];
   out_2518049210845615374[12] = delta_x[12] + nom_x[12];
   out_2518049210845615374[13] = delta_x[13] + nom_x[13];
   out_2518049210845615374[14] = delta_x[14] + nom_x[14];
   out_2518049210845615374[15] = delta_x[15] + nom_x[15];
   out_2518049210845615374[16] = delta_x[16] + nom_x[16];
   out_2518049210845615374[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2755207038947390240) {
   out_2755207038947390240[0] = -nom_x[0] + true_x[0];
   out_2755207038947390240[1] = -nom_x[1] + true_x[1];
   out_2755207038947390240[2] = -nom_x[2] + true_x[2];
   out_2755207038947390240[3] = -nom_x[3] + true_x[3];
   out_2755207038947390240[4] = -nom_x[4] + true_x[4];
   out_2755207038947390240[5] = -nom_x[5] + true_x[5];
   out_2755207038947390240[6] = -nom_x[6] + true_x[6];
   out_2755207038947390240[7] = -nom_x[7] + true_x[7];
   out_2755207038947390240[8] = -nom_x[8] + true_x[8];
   out_2755207038947390240[9] = -nom_x[9] + true_x[9];
   out_2755207038947390240[10] = -nom_x[10] + true_x[10];
   out_2755207038947390240[11] = -nom_x[11] + true_x[11];
   out_2755207038947390240[12] = -nom_x[12] + true_x[12];
   out_2755207038947390240[13] = -nom_x[13] + true_x[13];
   out_2755207038947390240[14] = -nom_x[14] + true_x[14];
   out_2755207038947390240[15] = -nom_x[15] + true_x[15];
   out_2755207038947390240[16] = -nom_x[16] + true_x[16];
   out_2755207038947390240[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6204315815235754507) {
   out_6204315815235754507[0] = 1.0;
   out_6204315815235754507[1] = 0.0;
   out_6204315815235754507[2] = 0.0;
   out_6204315815235754507[3] = 0.0;
   out_6204315815235754507[4] = 0.0;
   out_6204315815235754507[5] = 0.0;
   out_6204315815235754507[6] = 0.0;
   out_6204315815235754507[7] = 0.0;
   out_6204315815235754507[8] = 0.0;
   out_6204315815235754507[9] = 0.0;
   out_6204315815235754507[10] = 0.0;
   out_6204315815235754507[11] = 0.0;
   out_6204315815235754507[12] = 0.0;
   out_6204315815235754507[13] = 0.0;
   out_6204315815235754507[14] = 0.0;
   out_6204315815235754507[15] = 0.0;
   out_6204315815235754507[16] = 0.0;
   out_6204315815235754507[17] = 0.0;
   out_6204315815235754507[18] = 0.0;
   out_6204315815235754507[19] = 1.0;
   out_6204315815235754507[20] = 0.0;
   out_6204315815235754507[21] = 0.0;
   out_6204315815235754507[22] = 0.0;
   out_6204315815235754507[23] = 0.0;
   out_6204315815235754507[24] = 0.0;
   out_6204315815235754507[25] = 0.0;
   out_6204315815235754507[26] = 0.0;
   out_6204315815235754507[27] = 0.0;
   out_6204315815235754507[28] = 0.0;
   out_6204315815235754507[29] = 0.0;
   out_6204315815235754507[30] = 0.0;
   out_6204315815235754507[31] = 0.0;
   out_6204315815235754507[32] = 0.0;
   out_6204315815235754507[33] = 0.0;
   out_6204315815235754507[34] = 0.0;
   out_6204315815235754507[35] = 0.0;
   out_6204315815235754507[36] = 0.0;
   out_6204315815235754507[37] = 0.0;
   out_6204315815235754507[38] = 1.0;
   out_6204315815235754507[39] = 0.0;
   out_6204315815235754507[40] = 0.0;
   out_6204315815235754507[41] = 0.0;
   out_6204315815235754507[42] = 0.0;
   out_6204315815235754507[43] = 0.0;
   out_6204315815235754507[44] = 0.0;
   out_6204315815235754507[45] = 0.0;
   out_6204315815235754507[46] = 0.0;
   out_6204315815235754507[47] = 0.0;
   out_6204315815235754507[48] = 0.0;
   out_6204315815235754507[49] = 0.0;
   out_6204315815235754507[50] = 0.0;
   out_6204315815235754507[51] = 0.0;
   out_6204315815235754507[52] = 0.0;
   out_6204315815235754507[53] = 0.0;
   out_6204315815235754507[54] = 0.0;
   out_6204315815235754507[55] = 0.0;
   out_6204315815235754507[56] = 0.0;
   out_6204315815235754507[57] = 1.0;
   out_6204315815235754507[58] = 0.0;
   out_6204315815235754507[59] = 0.0;
   out_6204315815235754507[60] = 0.0;
   out_6204315815235754507[61] = 0.0;
   out_6204315815235754507[62] = 0.0;
   out_6204315815235754507[63] = 0.0;
   out_6204315815235754507[64] = 0.0;
   out_6204315815235754507[65] = 0.0;
   out_6204315815235754507[66] = 0.0;
   out_6204315815235754507[67] = 0.0;
   out_6204315815235754507[68] = 0.0;
   out_6204315815235754507[69] = 0.0;
   out_6204315815235754507[70] = 0.0;
   out_6204315815235754507[71] = 0.0;
   out_6204315815235754507[72] = 0.0;
   out_6204315815235754507[73] = 0.0;
   out_6204315815235754507[74] = 0.0;
   out_6204315815235754507[75] = 0.0;
   out_6204315815235754507[76] = 1.0;
   out_6204315815235754507[77] = 0.0;
   out_6204315815235754507[78] = 0.0;
   out_6204315815235754507[79] = 0.0;
   out_6204315815235754507[80] = 0.0;
   out_6204315815235754507[81] = 0.0;
   out_6204315815235754507[82] = 0.0;
   out_6204315815235754507[83] = 0.0;
   out_6204315815235754507[84] = 0.0;
   out_6204315815235754507[85] = 0.0;
   out_6204315815235754507[86] = 0.0;
   out_6204315815235754507[87] = 0.0;
   out_6204315815235754507[88] = 0.0;
   out_6204315815235754507[89] = 0.0;
   out_6204315815235754507[90] = 0.0;
   out_6204315815235754507[91] = 0.0;
   out_6204315815235754507[92] = 0.0;
   out_6204315815235754507[93] = 0.0;
   out_6204315815235754507[94] = 0.0;
   out_6204315815235754507[95] = 1.0;
   out_6204315815235754507[96] = 0.0;
   out_6204315815235754507[97] = 0.0;
   out_6204315815235754507[98] = 0.0;
   out_6204315815235754507[99] = 0.0;
   out_6204315815235754507[100] = 0.0;
   out_6204315815235754507[101] = 0.0;
   out_6204315815235754507[102] = 0.0;
   out_6204315815235754507[103] = 0.0;
   out_6204315815235754507[104] = 0.0;
   out_6204315815235754507[105] = 0.0;
   out_6204315815235754507[106] = 0.0;
   out_6204315815235754507[107] = 0.0;
   out_6204315815235754507[108] = 0.0;
   out_6204315815235754507[109] = 0.0;
   out_6204315815235754507[110] = 0.0;
   out_6204315815235754507[111] = 0.0;
   out_6204315815235754507[112] = 0.0;
   out_6204315815235754507[113] = 0.0;
   out_6204315815235754507[114] = 1.0;
   out_6204315815235754507[115] = 0.0;
   out_6204315815235754507[116] = 0.0;
   out_6204315815235754507[117] = 0.0;
   out_6204315815235754507[118] = 0.0;
   out_6204315815235754507[119] = 0.0;
   out_6204315815235754507[120] = 0.0;
   out_6204315815235754507[121] = 0.0;
   out_6204315815235754507[122] = 0.0;
   out_6204315815235754507[123] = 0.0;
   out_6204315815235754507[124] = 0.0;
   out_6204315815235754507[125] = 0.0;
   out_6204315815235754507[126] = 0.0;
   out_6204315815235754507[127] = 0.0;
   out_6204315815235754507[128] = 0.0;
   out_6204315815235754507[129] = 0.0;
   out_6204315815235754507[130] = 0.0;
   out_6204315815235754507[131] = 0.0;
   out_6204315815235754507[132] = 0.0;
   out_6204315815235754507[133] = 1.0;
   out_6204315815235754507[134] = 0.0;
   out_6204315815235754507[135] = 0.0;
   out_6204315815235754507[136] = 0.0;
   out_6204315815235754507[137] = 0.0;
   out_6204315815235754507[138] = 0.0;
   out_6204315815235754507[139] = 0.0;
   out_6204315815235754507[140] = 0.0;
   out_6204315815235754507[141] = 0.0;
   out_6204315815235754507[142] = 0.0;
   out_6204315815235754507[143] = 0.0;
   out_6204315815235754507[144] = 0.0;
   out_6204315815235754507[145] = 0.0;
   out_6204315815235754507[146] = 0.0;
   out_6204315815235754507[147] = 0.0;
   out_6204315815235754507[148] = 0.0;
   out_6204315815235754507[149] = 0.0;
   out_6204315815235754507[150] = 0.0;
   out_6204315815235754507[151] = 0.0;
   out_6204315815235754507[152] = 1.0;
   out_6204315815235754507[153] = 0.0;
   out_6204315815235754507[154] = 0.0;
   out_6204315815235754507[155] = 0.0;
   out_6204315815235754507[156] = 0.0;
   out_6204315815235754507[157] = 0.0;
   out_6204315815235754507[158] = 0.0;
   out_6204315815235754507[159] = 0.0;
   out_6204315815235754507[160] = 0.0;
   out_6204315815235754507[161] = 0.0;
   out_6204315815235754507[162] = 0.0;
   out_6204315815235754507[163] = 0.0;
   out_6204315815235754507[164] = 0.0;
   out_6204315815235754507[165] = 0.0;
   out_6204315815235754507[166] = 0.0;
   out_6204315815235754507[167] = 0.0;
   out_6204315815235754507[168] = 0.0;
   out_6204315815235754507[169] = 0.0;
   out_6204315815235754507[170] = 0.0;
   out_6204315815235754507[171] = 1.0;
   out_6204315815235754507[172] = 0.0;
   out_6204315815235754507[173] = 0.0;
   out_6204315815235754507[174] = 0.0;
   out_6204315815235754507[175] = 0.0;
   out_6204315815235754507[176] = 0.0;
   out_6204315815235754507[177] = 0.0;
   out_6204315815235754507[178] = 0.0;
   out_6204315815235754507[179] = 0.0;
   out_6204315815235754507[180] = 0.0;
   out_6204315815235754507[181] = 0.0;
   out_6204315815235754507[182] = 0.0;
   out_6204315815235754507[183] = 0.0;
   out_6204315815235754507[184] = 0.0;
   out_6204315815235754507[185] = 0.0;
   out_6204315815235754507[186] = 0.0;
   out_6204315815235754507[187] = 0.0;
   out_6204315815235754507[188] = 0.0;
   out_6204315815235754507[189] = 0.0;
   out_6204315815235754507[190] = 1.0;
   out_6204315815235754507[191] = 0.0;
   out_6204315815235754507[192] = 0.0;
   out_6204315815235754507[193] = 0.0;
   out_6204315815235754507[194] = 0.0;
   out_6204315815235754507[195] = 0.0;
   out_6204315815235754507[196] = 0.0;
   out_6204315815235754507[197] = 0.0;
   out_6204315815235754507[198] = 0.0;
   out_6204315815235754507[199] = 0.0;
   out_6204315815235754507[200] = 0.0;
   out_6204315815235754507[201] = 0.0;
   out_6204315815235754507[202] = 0.0;
   out_6204315815235754507[203] = 0.0;
   out_6204315815235754507[204] = 0.0;
   out_6204315815235754507[205] = 0.0;
   out_6204315815235754507[206] = 0.0;
   out_6204315815235754507[207] = 0.0;
   out_6204315815235754507[208] = 0.0;
   out_6204315815235754507[209] = 1.0;
   out_6204315815235754507[210] = 0.0;
   out_6204315815235754507[211] = 0.0;
   out_6204315815235754507[212] = 0.0;
   out_6204315815235754507[213] = 0.0;
   out_6204315815235754507[214] = 0.0;
   out_6204315815235754507[215] = 0.0;
   out_6204315815235754507[216] = 0.0;
   out_6204315815235754507[217] = 0.0;
   out_6204315815235754507[218] = 0.0;
   out_6204315815235754507[219] = 0.0;
   out_6204315815235754507[220] = 0.0;
   out_6204315815235754507[221] = 0.0;
   out_6204315815235754507[222] = 0.0;
   out_6204315815235754507[223] = 0.0;
   out_6204315815235754507[224] = 0.0;
   out_6204315815235754507[225] = 0.0;
   out_6204315815235754507[226] = 0.0;
   out_6204315815235754507[227] = 0.0;
   out_6204315815235754507[228] = 1.0;
   out_6204315815235754507[229] = 0.0;
   out_6204315815235754507[230] = 0.0;
   out_6204315815235754507[231] = 0.0;
   out_6204315815235754507[232] = 0.0;
   out_6204315815235754507[233] = 0.0;
   out_6204315815235754507[234] = 0.0;
   out_6204315815235754507[235] = 0.0;
   out_6204315815235754507[236] = 0.0;
   out_6204315815235754507[237] = 0.0;
   out_6204315815235754507[238] = 0.0;
   out_6204315815235754507[239] = 0.0;
   out_6204315815235754507[240] = 0.0;
   out_6204315815235754507[241] = 0.0;
   out_6204315815235754507[242] = 0.0;
   out_6204315815235754507[243] = 0.0;
   out_6204315815235754507[244] = 0.0;
   out_6204315815235754507[245] = 0.0;
   out_6204315815235754507[246] = 0.0;
   out_6204315815235754507[247] = 1.0;
   out_6204315815235754507[248] = 0.0;
   out_6204315815235754507[249] = 0.0;
   out_6204315815235754507[250] = 0.0;
   out_6204315815235754507[251] = 0.0;
   out_6204315815235754507[252] = 0.0;
   out_6204315815235754507[253] = 0.0;
   out_6204315815235754507[254] = 0.0;
   out_6204315815235754507[255] = 0.0;
   out_6204315815235754507[256] = 0.0;
   out_6204315815235754507[257] = 0.0;
   out_6204315815235754507[258] = 0.0;
   out_6204315815235754507[259] = 0.0;
   out_6204315815235754507[260] = 0.0;
   out_6204315815235754507[261] = 0.0;
   out_6204315815235754507[262] = 0.0;
   out_6204315815235754507[263] = 0.0;
   out_6204315815235754507[264] = 0.0;
   out_6204315815235754507[265] = 0.0;
   out_6204315815235754507[266] = 1.0;
   out_6204315815235754507[267] = 0.0;
   out_6204315815235754507[268] = 0.0;
   out_6204315815235754507[269] = 0.0;
   out_6204315815235754507[270] = 0.0;
   out_6204315815235754507[271] = 0.0;
   out_6204315815235754507[272] = 0.0;
   out_6204315815235754507[273] = 0.0;
   out_6204315815235754507[274] = 0.0;
   out_6204315815235754507[275] = 0.0;
   out_6204315815235754507[276] = 0.0;
   out_6204315815235754507[277] = 0.0;
   out_6204315815235754507[278] = 0.0;
   out_6204315815235754507[279] = 0.0;
   out_6204315815235754507[280] = 0.0;
   out_6204315815235754507[281] = 0.0;
   out_6204315815235754507[282] = 0.0;
   out_6204315815235754507[283] = 0.0;
   out_6204315815235754507[284] = 0.0;
   out_6204315815235754507[285] = 1.0;
   out_6204315815235754507[286] = 0.0;
   out_6204315815235754507[287] = 0.0;
   out_6204315815235754507[288] = 0.0;
   out_6204315815235754507[289] = 0.0;
   out_6204315815235754507[290] = 0.0;
   out_6204315815235754507[291] = 0.0;
   out_6204315815235754507[292] = 0.0;
   out_6204315815235754507[293] = 0.0;
   out_6204315815235754507[294] = 0.0;
   out_6204315815235754507[295] = 0.0;
   out_6204315815235754507[296] = 0.0;
   out_6204315815235754507[297] = 0.0;
   out_6204315815235754507[298] = 0.0;
   out_6204315815235754507[299] = 0.0;
   out_6204315815235754507[300] = 0.0;
   out_6204315815235754507[301] = 0.0;
   out_6204315815235754507[302] = 0.0;
   out_6204315815235754507[303] = 0.0;
   out_6204315815235754507[304] = 1.0;
   out_6204315815235754507[305] = 0.0;
   out_6204315815235754507[306] = 0.0;
   out_6204315815235754507[307] = 0.0;
   out_6204315815235754507[308] = 0.0;
   out_6204315815235754507[309] = 0.0;
   out_6204315815235754507[310] = 0.0;
   out_6204315815235754507[311] = 0.0;
   out_6204315815235754507[312] = 0.0;
   out_6204315815235754507[313] = 0.0;
   out_6204315815235754507[314] = 0.0;
   out_6204315815235754507[315] = 0.0;
   out_6204315815235754507[316] = 0.0;
   out_6204315815235754507[317] = 0.0;
   out_6204315815235754507[318] = 0.0;
   out_6204315815235754507[319] = 0.0;
   out_6204315815235754507[320] = 0.0;
   out_6204315815235754507[321] = 0.0;
   out_6204315815235754507[322] = 0.0;
   out_6204315815235754507[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3663143979824986218) {
   out_3663143979824986218[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3663143979824986218[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3663143979824986218[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3663143979824986218[3] = dt*state[12] + state[3];
   out_3663143979824986218[4] = dt*state[13] + state[4];
   out_3663143979824986218[5] = dt*state[14] + state[5];
   out_3663143979824986218[6] = state[6];
   out_3663143979824986218[7] = state[7];
   out_3663143979824986218[8] = state[8];
   out_3663143979824986218[9] = state[9];
   out_3663143979824986218[10] = state[10];
   out_3663143979824986218[11] = state[11];
   out_3663143979824986218[12] = state[12];
   out_3663143979824986218[13] = state[13];
   out_3663143979824986218[14] = state[14];
   out_3663143979824986218[15] = state[15];
   out_3663143979824986218[16] = state[16];
   out_3663143979824986218[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4571629892392166330) {
   out_4571629892392166330[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4571629892392166330[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4571629892392166330[2] = 0;
   out_4571629892392166330[3] = 0;
   out_4571629892392166330[4] = 0;
   out_4571629892392166330[5] = 0;
   out_4571629892392166330[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4571629892392166330[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4571629892392166330[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4571629892392166330[9] = 0;
   out_4571629892392166330[10] = 0;
   out_4571629892392166330[11] = 0;
   out_4571629892392166330[12] = 0;
   out_4571629892392166330[13] = 0;
   out_4571629892392166330[14] = 0;
   out_4571629892392166330[15] = 0;
   out_4571629892392166330[16] = 0;
   out_4571629892392166330[17] = 0;
   out_4571629892392166330[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4571629892392166330[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4571629892392166330[20] = 0;
   out_4571629892392166330[21] = 0;
   out_4571629892392166330[22] = 0;
   out_4571629892392166330[23] = 0;
   out_4571629892392166330[24] = 0;
   out_4571629892392166330[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4571629892392166330[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4571629892392166330[27] = 0;
   out_4571629892392166330[28] = 0;
   out_4571629892392166330[29] = 0;
   out_4571629892392166330[30] = 0;
   out_4571629892392166330[31] = 0;
   out_4571629892392166330[32] = 0;
   out_4571629892392166330[33] = 0;
   out_4571629892392166330[34] = 0;
   out_4571629892392166330[35] = 0;
   out_4571629892392166330[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4571629892392166330[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4571629892392166330[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4571629892392166330[39] = 0;
   out_4571629892392166330[40] = 0;
   out_4571629892392166330[41] = 0;
   out_4571629892392166330[42] = 0;
   out_4571629892392166330[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4571629892392166330[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4571629892392166330[45] = 0;
   out_4571629892392166330[46] = 0;
   out_4571629892392166330[47] = 0;
   out_4571629892392166330[48] = 0;
   out_4571629892392166330[49] = 0;
   out_4571629892392166330[50] = 0;
   out_4571629892392166330[51] = 0;
   out_4571629892392166330[52] = 0;
   out_4571629892392166330[53] = 0;
   out_4571629892392166330[54] = 0;
   out_4571629892392166330[55] = 0;
   out_4571629892392166330[56] = 0;
   out_4571629892392166330[57] = 1;
   out_4571629892392166330[58] = 0;
   out_4571629892392166330[59] = 0;
   out_4571629892392166330[60] = 0;
   out_4571629892392166330[61] = 0;
   out_4571629892392166330[62] = 0;
   out_4571629892392166330[63] = 0;
   out_4571629892392166330[64] = 0;
   out_4571629892392166330[65] = 0;
   out_4571629892392166330[66] = dt;
   out_4571629892392166330[67] = 0;
   out_4571629892392166330[68] = 0;
   out_4571629892392166330[69] = 0;
   out_4571629892392166330[70] = 0;
   out_4571629892392166330[71] = 0;
   out_4571629892392166330[72] = 0;
   out_4571629892392166330[73] = 0;
   out_4571629892392166330[74] = 0;
   out_4571629892392166330[75] = 0;
   out_4571629892392166330[76] = 1;
   out_4571629892392166330[77] = 0;
   out_4571629892392166330[78] = 0;
   out_4571629892392166330[79] = 0;
   out_4571629892392166330[80] = 0;
   out_4571629892392166330[81] = 0;
   out_4571629892392166330[82] = 0;
   out_4571629892392166330[83] = 0;
   out_4571629892392166330[84] = 0;
   out_4571629892392166330[85] = dt;
   out_4571629892392166330[86] = 0;
   out_4571629892392166330[87] = 0;
   out_4571629892392166330[88] = 0;
   out_4571629892392166330[89] = 0;
   out_4571629892392166330[90] = 0;
   out_4571629892392166330[91] = 0;
   out_4571629892392166330[92] = 0;
   out_4571629892392166330[93] = 0;
   out_4571629892392166330[94] = 0;
   out_4571629892392166330[95] = 1;
   out_4571629892392166330[96] = 0;
   out_4571629892392166330[97] = 0;
   out_4571629892392166330[98] = 0;
   out_4571629892392166330[99] = 0;
   out_4571629892392166330[100] = 0;
   out_4571629892392166330[101] = 0;
   out_4571629892392166330[102] = 0;
   out_4571629892392166330[103] = 0;
   out_4571629892392166330[104] = dt;
   out_4571629892392166330[105] = 0;
   out_4571629892392166330[106] = 0;
   out_4571629892392166330[107] = 0;
   out_4571629892392166330[108] = 0;
   out_4571629892392166330[109] = 0;
   out_4571629892392166330[110] = 0;
   out_4571629892392166330[111] = 0;
   out_4571629892392166330[112] = 0;
   out_4571629892392166330[113] = 0;
   out_4571629892392166330[114] = 1;
   out_4571629892392166330[115] = 0;
   out_4571629892392166330[116] = 0;
   out_4571629892392166330[117] = 0;
   out_4571629892392166330[118] = 0;
   out_4571629892392166330[119] = 0;
   out_4571629892392166330[120] = 0;
   out_4571629892392166330[121] = 0;
   out_4571629892392166330[122] = 0;
   out_4571629892392166330[123] = 0;
   out_4571629892392166330[124] = 0;
   out_4571629892392166330[125] = 0;
   out_4571629892392166330[126] = 0;
   out_4571629892392166330[127] = 0;
   out_4571629892392166330[128] = 0;
   out_4571629892392166330[129] = 0;
   out_4571629892392166330[130] = 0;
   out_4571629892392166330[131] = 0;
   out_4571629892392166330[132] = 0;
   out_4571629892392166330[133] = 1;
   out_4571629892392166330[134] = 0;
   out_4571629892392166330[135] = 0;
   out_4571629892392166330[136] = 0;
   out_4571629892392166330[137] = 0;
   out_4571629892392166330[138] = 0;
   out_4571629892392166330[139] = 0;
   out_4571629892392166330[140] = 0;
   out_4571629892392166330[141] = 0;
   out_4571629892392166330[142] = 0;
   out_4571629892392166330[143] = 0;
   out_4571629892392166330[144] = 0;
   out_4571629892392166330[145] = 0;
   out_4571629892392166330[146] = 0;
   out_4571629892392166330[147] = 0;
   out_4571629892392166330[148] = 0;
   out_4571629892392166330[149] = 0;
   out_4571629892392166330[150] = 0;
   out_4571629892392166330[151] = 0;
   out_4571629892392166330[152] = 1;
   out_4571629892392166330[153] = 0;
   out_4571629892392166330[154] = 0;
   out_4571629892392166330[155] = 0;
   out_4571629892392166330[156] = 0;
   out_4571629892392166330[157] = 0;
   out_4571629892392166330[158] = 0;
   out_4571629892392166330[159] = 0;
   out_4571629892392166330[160] = 0;
   out_4571629892392166330[161] = 0;
   out_4571629892392166330[162] = 0;
   out_4571629892392166330[163] = 0;
   out_4571629892392166330[164] = 0;
   out_4571629892392166330[165] = 0;
   out_4571629892392166330[166] = 0;
   out_4571629892392166330[167] = 0;
   out_4571629892392166330[168] = 0;
   out_4571629892392166330[169] = 0;
   out_4571629892392166330[170] = 0;
   out_4571629892392166330[171] = 1;
   out_4571629892392166330[172] = 0;
   out_4571629892392166330[173] = 0;
   out_4571629892392166330[174] = 0;
   out_4571629892392166330[175] = 0;
   out_4571629892392166330[176] = 0;
   out_4571629892392166330[177] = 0;
   out_4571629892392166330[178] = 0;
   out_4571629892392166330[179] = 0;
   out_4571629892392166330[180] = 0;
   out_4571629892392166330[181] = 0;
   out_4571629892392166330[182] = 0;
   out_4571629892392166330[183] = 0;
   out_4571629892392166330[184] = 0;
   out_4571629892392166330[185] = 0;
   out_4571629892392166330[186] = 0;
   out_4571629892392166330[187] = 0;
   out_4571629892392166330[188] = 0;
   out_4571629892392166330[189] = 0;
   out_4571629892392166330[190] = 1;
   out_4571629892392166330[191] = 0;
   out_4571629892392166330[192] = 0;
   out_4571629892392166330[193] = 0;
   out_4571629892392166330[194] = 0;
   out_4571629892392166330[195] = 0;
   out_4571629892392166330[196] = 0;
   out_4571629892392166330[197] = 0;
   out_4571629892392166330[198] = 0;
   out_4571629892392166330[199] = 0;
   out_4571629892392166330[200] = 0;
   out_4571629892392166330[201] = 0;
   out_4571629892392166330[202] = 0;
   out_4571629892392166330[203] = 0;
   out_4571629892392166330[204] = 0;
   out_4571629892392166330[205] = 0;
   out_4571629892392166330[206] = 0;
   out_4571629892392166330[207] = 0;
   out_4571629892392166330[208] = 0;
   out_4571629892392166330[209] = 1;
   out_4571629892392166330[210] = 0;
   out_4571629892392166330[211] = 0;
   out_4571629892392166330[212] = 0;
   out_4571629892392166330[213] = 0;
   out_4571629892392166330[214] = 0;
   out_4571629892392166330[215] = 0;
   out_4571629892392166330[216] = 0;
   out_4571629892392166330[217] = 0;
   out_4571629892392166330[218] = 0;
   out_4571629892392166330[219] = 0;
   out_4571629892392166330[220] = 0;
   out_4571629892392166330[221] = 0;
   out_4571629892392166330[222] = 0;
   out_4571629892392166330[223] = 0;
   out_4571629892392166330[224] = 0;
   out_4571629892392166330[225] = 0;
   out_4571629892392166330[226] = 0;
   out_4571629892392166330[227] = 0;
   out_4571629892392166330[228] = 1;
   out_4571629892392166330[229] = 0;
   out_4571629892392166330[230] = 0;
   out_4571629892392166330[231] = 0;
   out_4571629892392166330[232] = 0;
   out_4571629892392166330[233] = 0;
   out_4571629892392166330[234] = 0;
   out_4571629892392166330[235] = 0;
   out_4571629892392166330[236] = 0;
   out_4571629892392166330[237] = 0;
   out_4571629892392166330[238] = 0;
   out_4571629892392166330[239] = 0;
   out_4571629892392166330[240] = 0;
   out_4571629892392166330[241] = 0;
   out_4571629892392166330[242] = 0;
   out_4571629892392166330[243] = 0;
   out_4571629892392166330[244] = 0;
   out_4571629892392166330[245] = 0;
   out_4571629892392166330[246] = 0;
   out_4571629892392166330[247] = 1;
   out_4571629892392166330[248] = 0;
   out_4571629892392166330[249] = 0;
   out_4571629892392166330[250] = 0;
   out_4571629892392166330[251] = 0;
   out_4571629892392166330[252] = 0;
   out_4571629892392166330[253] = 0;
   out_4571629892392166330[254] = 0;
   out_4571629892392166330[255] = 0;
   out_4571629892392166330[256] = 0;
   out_4571629892392166330[257] = 0;
   out_4571629892392166330[258] = 0;
   out_4571629892392166330[259] = 0;
   out_4571629892392166330[260] = 0;
   out_4571629892392166330[261] = 0;
   out_4571629892392166330[262] = 0;
   out_4571629892392166330[263] = 0;
   out_4571629892392166330[264] = 0;
   out_4571629892392166330[265] = 0;
   out_4571629892392166330[266] = 1;
   out_4571629892392166330[267] = 0;
   out_4571629892392166330[268] = 0;
   out_4571629892392166330[269] = 0;
   out_4571629892392166330[270] = 0;
   out_4571629892392166330[271] = 0;
   out_4571629892392166330[272] = 0;
   out_4571629892392166330[273] = 0;
   out_4571629892392166330[274] = 0;
   out_4571629892392166330[275] = 0;
   out_4571629892392166330[276] = 0;
   out_4571629892392166330[277] = 0;
   out_4571629892392166330[278] = 0;
   out_4571629892392166330[279] = 0;
   out_4571629892392166330[280] = 0;
   out_4571629892392166330[281] = 0;
   out_4571629892392166330[282] = 0;
   out_4571629892392166330[283] = 0;
   out_4571629892392166330[284] = 0;
   out_4571629892392166330[285] = 1;
   out_4571629892392166330[286] = 0;
   out_4571629892392166330[287] = 0;
   out_4571629892392166330[288] = 0;
   out_4571629892392166330[289] = 0;
   out_4571629892392166330[290] = 0;
   out_4571629892392166330[291] = 0;
   out_4571629892392166330[292] = 0;
   out_4571629892392166330[293] = 0;
   out_4571629892392166330[294] = 0;
   out_4571629892392166330[295] = 0;
   out_4571629892392166330[296] = 0;
   out_4571629892392166330[297] = 0;
   out_4571629892392166330[298] = 0;
   out_4571629892392166330[299] = 0;
   out_4571629892392166330[300] = 0;
   out_4571629892392166330[301] = 0;
   out_4571629892392166330[302] = 0;
   out_4571629892392166330[303] = 0;
   out_4571629892392166330[304] = 1;
   out_4571629892392166330[305] = 0;
   out_4571629892392166330[306] = 0;
   out_4571629892392166330[307] = 0;
   out_4571629892392166330[308] = 0;
   out_4571629892392166330[309] = 0;
   out_4571629892392166330[310] = 0;
   out_4571629892392166330[311] = 0;
   out_4571629892392166330[312] = 0;
   out_4571629892392166330[313] = 0;
   out_4571629892392166330[314] = 0;
   out_4571629892392166330[315] = 0;
   out_4571629892392166330[316] = 0;
   out_4571629892392166330[317] = 0;
   out_4571629892392166330[318] = 0;
   out_4571629892392166330[319] = 0;
   out_4571629892392166330[320] = 0;
   out_4571629892392166330[321] = 0;
   out_4571629892392166330[322] = 0;
   out_4571629892392166330[323] = 1;
}
void h_4(double *state, double *unused, double *out_3075251833360823692) {
   out_3075251833360823692[0] = state[6] + state[9];
   out_3075251833360823692[1] = state[7] + state[10];
   out_3075251833360823692[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_356234008483795786) {
   out_356234008483795786[0] = 0;
   out_356234008483795786[1] = 0;
   out_356234008483795786[2] = 0;
   out_356234008483795786[3] = 0;
   out_356234008483795786[4] = 0;
   out_356234008483795786[5] = 0;
   out_356234008483795786[6] = 1;
   out_356234008483795786[7] = 0;
   out_356234008483795786[8] = 0;
   out_356234008483795786[9] = 1;
   out_356234008483795786[10] = 0;
   out_356234008483795786[11] = 0;
   out_356234008483795786[12] = 0;
   out_356234008483795786[13] = 0;
   out_356234008483795786[14] = 0;
   out_356234008483795786[15] = 0;
   out_356234008483795786[16] = 0;
   out_356234008483795786[17] = 0;
   out_356234008483795786[18] = 0;
   out_356234008483795786[19] = 0;
   out_356234008483795786[20] = 0;
   out_356234008483795786[21] = 0;
   out_356234008483795786[22] = 0;
   out_356234008483795786[23] = 0;
   out_356234008483795786[24] = 0;
   out_356234008483795786[25] = 1;
   out_356234008483795786[26] = 0;
   out_356234008483795786[27] = 0;
   out_356234008483795786[28] = 1;
   out_356234008483795786[29] = 0;
   out_356234008483795786[30] = 0;
   out_356234008483795786[31] = 0;
   out_356234008483795786[32] = 0;
   out_356234008483795786[33] = 0;
   out_356234008483795786[34] = 0;
   out_356234008483795786[35] = 0;
   out_356234008483795786[36] = 0;
   out_356234008483795786[37] = 0;
   out_356234008483795786[38] = 0;
   out_356234008483795786[39] = 0;
   out_356234008483795786[40] = 0;
   out_356234008483795786[41] = 0;
   out_356234008483795786[42] = 0;
   out_356234008483795786[43] = 0;
   out_356234008483795786[44] = 1;
   out_356234008483795786[45] = 0;
   out_356234008483795786[46] = 0;
   out_356234008483795786[47] = 1;
   out_356234008483795786[48] = 0;
   out_356234008483795786[49] = 0;
   out_356234008483795786[50] = 0;
   out_356234008483795786[51] = 0;
   out_356234008483795786[52] = 0;
   out_356234008483795786[53] = 0;
}
void h_10(double *state, double *unused, double *out_6480937781888301917) {
   out_6480937781888301917[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6480937781888301917[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6480937781888301917[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4149501873649148089) {
   out_4149501873649148089[0] = 0;
   out_4149501873649148089[1] = 9.8100000000000005*cos(state[1]);
   out_4149501873649148089[2] = 0;
   out_4149501873649148089[3] = 0;
   out_4149501873649148089[4] = -state[8];
   out_4149501873649148089[5] = state[7];
   out_4149501873649148089[6] = 0;
   out_4149501873649148089[7] = state[5];
   out_4149501873649148089[8] = -state[4];
   out_4149501873649148089[9] = 0;
   out_4149501873649148089[10] = 0;
   out_4149501873649148089[11] = 0;
   out_4149501873649148089[12] = 1;
   out_4149501873649148089[13] = 0;
   out_4149501873649148089[14] = 0;
   out_4149501873649148089[15] = 1;
   out_4149501873649148089[16] = 0;
   out_4149501873649148089[17] = 0;
   out_4149501873649148089[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4149501873649148089[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4149501873649148089[20] = 0;
   out_4149501873649148089[21] = state[8];
   out_4149501873649148089[22] = 0;
   out_4149501873649148089[23] = -state[6];
   out_4149501873649148089[24] = -state[5];
   out_4149501873649148089[25] = 0;
   out_4149501873649148089[26] = state[3];
   out_4149501873649148089[27] = 0;
   out_4149501873649148089[28] = 0;
   out_4149501873649148089[29] = 0;
   out_4149501873649148089[30] = 0;
   out_4149501873649148089[31] = 1;
   out_4149501873649148089[32] = 0;
   out_4149501873649148089[33] = 0;
   out_4149501873649148089[34] = 1;
   out_4149501873649148089[35] = 0;
   out_4149501873649148089[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4149501873649148089[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4149501873649148089[38] = 0;
   out_4149501873649148089[39] = -state[7];
   out_4149501873649148089[40] = state[6];
   out_4149501873649148089[41] = 0;
   out_4149501873649148089[42] = state[4];
   out_4149501873649148089[43] = -state[3];
   out_4149501873649148089[44] = 0;
   out_4149501873649148089[45] = 0;
   out_4149501873649148089[46] = 0;
   out_4149501873649148089[47] = 0;
   out_4149501873649148089[48] = 0;
   out_4149501873649148089[49] = 0;
   out_4149501873649148089[50] = 1;
   out_4149501873649148089[51] = 0;
   out_4149501873649148089[52] = 0;
   out_4149501873649148089[53] = 1;
}
void h_13(double *state, double *unused, double *out_7662763921635380582) {
   out_7662763921635380582[0] = state[3];
   out_7662763921635380582[1] = state[4];
   out_7662763921635380582[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3568507833816128587) {
   out_3568507833816128587[0] = 0;
   out_3568507833816128587[1] = 0;
   out_3568507833816128587[2] = 0;
   out_3568507833816128587[3] = 1;
   out_3568507833816128587[4] = 0;
   out_3568507833816128587[5] = 0;
   out_3568507833816128587[6] = 0;
   out_3568507833816128587[7] = 0;
   out_3568507833816128587[8] = 0;
   out_3568507833816128587[9] = 0;
   out_3568507833816128587[10] = 0;
   out_3568507833816128587[11] = 0;
   out_3568507833816128587[12] = 0;
   out_3568507833816128587[13] = 0;
   out_3568507833816128587[14] = 0;
   out_3568507833816128587[15] = 0;
   out_3568507833816128587[16] = 0;
   out_3568507833816128587[17] = 0;
   out_3568507833816128587[18] = 0;
   out_3568507833816128587[19] = 0;
   out_3568507833816128587[20] = 0;
   out_3568507833816128587[21] = 0;
   out_3568507833816128587[22] = 1;
   out_3568507833816128587[23] = 0;
   out_3568507833816128587[24] = 0;
   out_3568507833816128587[25] = 0;
   out_3568507833816128587[26] = 0;
   out_3568507833816128587[27] = 0;
   out_3568507833816128587[28] = 0;
   out_3568507833816128587[29] = 0;
   out_3568507833816128587[30] = 0;
   out_3568507833816128587[31] = 0;
   out_3568507833816128587[32] = 0;
   out_3568507833816128587[33] = 0;
   out_3568507833816128587[34] = 0;
   out_3568507833816128587[35] = 0;
   out_3568507833816128587[36] = 0;
   out_3568507833816128587[37] = 0;
   out_3568507833816128587[38] = 0;
   out_3568507833816128587[39] = 0;
   out_3568507833816128587[40] = 0;
   out_3568507833816128587[41] = 1;
   out_3568507833816128587[42] = 0;
   out_3568507833816128587[43] = 0;
   out_3568507833816128587[44] = 0;
   out_3568507833816128587[45] = 0;
   out_3568507833816128587[46] = 0;
   out_3568507833816128587[47] = 0;
   out_3568507833816128587[48] = 0;
   out_3568507833816128587[49] = 0;
   out_3568507833816128587[50] = 0;
   out_3568507833816128587[51] = 0;
   out_3568507833816128587[52] = 0;
   out_3568507833816128587[53] = 0;
}
void h_14(double *state, double *unused, double *out_2664141925041336229) {
   out_2664141925041336229[0] = state[6];
   out_2664141925041336229[1] = state[7];
   out_2664141925041336229[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4319474864823280315) {
   out_4319474864823280315[0] = 0;
   out_4319474864823280315[1] = 0;
   out_4319474864823280315[2] = 0;
   out_4319474864823280315[3] = 0;
   out_4319474864823280315[4] = 0;
   out_4319474864823280315[5] = 0;
   out_4319474864823280315[6] = 1;
   out_4319474864823280315[7] = 0;
   out_4319474864823280315[8] = 0;
   out_4319474864823280315[9] = 0;
   out_4319474864823280315[10] = 0;
   out_4319474864823280315[11] = 0;
   out_4319474864823280315[12] = 0;
   out_4319474864823280315[13] = 0;
   out_4319474864823280315[14] = 0;
   out_4319474864823280315[15] = 0;
   out_4319474864823280315[16] = 0;
   out_4319474864823280315[17] = 0;
   out_4319474864823280315[18] = 0;
   out_4319474864823280315[19] = 0;
   out_4319474864823280315[20] = 0;
   out_4319474864823280315[21] = 0;
   out_4319474864823280315[22] = 0;
   out_4319474864823280315[23] = 0;
   out_4319474864823280315[24] = 0;
   out_4319474864823280315[25] = 1;
   out_4319474864823280315[26] = 0;
   out_4319474864823280315[27] = 0;
   out_4319474864823280315[28] = 0;
   out_4319474864823280315[29] = 0;
   out_4319474864823280315[30] = 0;
   out_4319474864823280315[31] = 0;
   out_4319474864823280315[32] = 0;
   out_4319474864823280315[33] = 0;
   out_4319474864823280315[34] = 0;
   out_4319474864823280315[35] = 0;
   out_4319474864823280315[36] = 0;
   out_4319474864823280315[37] = 0;
   out_4319474864823280315[38] = 0;
   out_4319474864823280315[39] = 0;
   out_4319474864823280315[40] = 0;
   out_4319474864823280315[41] = 0;
   out_4319474864823280315[42] = 0;
   out_4319474864823280315[43] = 0;
   out_4319474864823280315[44] = 1;
   out_4319474864823280315[45] = 0;
   out_4319474864823280315[46] = 0;
   out_4319474864823280315[47] = 0;
   out_4319474864823280315[48] = 0;
   out_4319474864823280315[49] = 0;
   out_4319474864823280315[50] = 0;
   out_4319474864823280315[51] = 0;
   out_4319474864823280315[52] = 0;
   out_4319474864823280315[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2518049210845615374) {
  err_fun(nom_x, delta_x, out_2518049210845615374);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2755207038947390240) {
  inv_err_fun(nom_x, true_x, out_2755207038947390240);
}
void pose_H_mod_fun(double *state, double *out_6204315815235754507) {
  H_mod_fun(state, out_6204315815235754507);
}
void pose_f_fun(double *state, double dt, double *out_3663143979824986218) {
  f_fun(state,  dt, out_3663143979824986218);
}
void pose_F_fun(double *state, double dt, double *out_4571629892392166330) {
  F_fun(state,  dt, out_4571629892392166330);
}
void pose_h_4(double *state, double *unused, double *out_3075251833360823692) {
  h_4(state, unused, out_3075251833360823692);
}
void pose_H_4(double *state, double *unused, double *out_356234008483795786) {
  H_4(state, unused, out_356234008483795786);
}
void pose_h_10(double *state, double *unused, double *out_6480937781888301917) {
  h_10(state, unused, out_6480937781888301917);
}
void pose_H_10(double *state, double *unused, double *out_4149501873649148089) {
  H_10(state, unused, out_4149501873649148089);
}
void pose_h_13(double *state, double *unused, double *out_7662763921635380582) {
  h_13(state, unused, out_7662763921635380582);
}
void pose_H_13(double *state, double *unused, double *out_3568507833816128587) {
  H_13(state, unused, out_3568507833816128587);
}
void pose_h_14(double *state, double *unused, double *out_2664141925041336229) {
  h_14(state, unused, out_2664141925041336229);
}
void pose_H_14(double *state, double *unused, double *out_4319474864823280315) {
  H_14(state, unused, out_4319474864823280315);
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
