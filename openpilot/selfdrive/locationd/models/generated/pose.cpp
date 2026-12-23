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
void err_fun(double *nom_x, double *delta_x, double *out_123171153570584636) {
   out_123171153570584636[0] = delta_x[0] + nom_x[0];
   out_123171153570584636[1] = delta_x[1] + nom_x[1];
   out_123171153570584636[2] = delta_x[2] + nom_x[2];
   out_123171153570584636[3] = delta_x[3] + nom_x[3];
   out_123171153570584636[4] = delta_x[4] + nom_x[4];
   out_123171153570584636[5] = delta_x[5] + nom_x[5];
   out_123171153570584636[6] = delta_x[6] + nom_x[6];
   out_123171153570584636[7] = delta_x[7] + nom_x[7];
   out_123171153570584636[8] = delta_x[8] + nom_x[8];
   out_123171153570584636[9] = delta_x[9] + nom_x[9];
   out_123171153570584636[10] = delta_x[10] + nom_x[10];
   out_123171153570584636[11] = delta_x[11] + nom_x[11];
   out_123171153570584636[12] = delta_x[12] + nom_x[12];
   out_123171153570584636[13] = delta_x[13] + nom_x[13];
   out_123171153570584636[14] = delta_x[14] + nom_x[14];
   out_123171153570584636[15] = delta_x[15] + nom_x[15];
   out_123171153570584636[16] = delta_x[16] + nom_x[16];
   out_123171153570584636[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7108109453901944979) {
   out_7108109453901944979[0] = -nom_x[0] + true_x[0];
   out_7108109453901944979[1] = -nom_x[1] + true_x[1];
   out_7108109453901944979[2] = -nom_x[2] + true_x[2];
   out_7108109453901944979[3] = -nom_x[3] + true_x[3];
   out_7108109453901944979[4] = -nom_x[4] + true_x[4];
   out_7108109453901944979[5] = -nom_x[5] + true_x[5];
   out_7108109453901944979[6] = -nom_x[6] + true_x[6];
   out_7108109453901944979[7] = -nom_x[7] + true_x[7];
   out_7108109453901944979[8] = -nom_x[8] + true_x[8];
   out_7108109453901944979[9] = -nom_x[9] + true_x[9];
   out_7108109453901944979[10] = -nom_x[10] + true_x[10];
   out_7108109453901944979[11] = -nom_x[11] + true_x[11];
   out_7108109453901944979[12] = -nom_x[12] + true_x[12];
   out_7108109453901944979[13] = -nom_x[13] + true_x[13];
   out_7108109453901944979[14] = -nom_x[14] + true_x[14];
   out_7108109453901944979[15] = -nom_x[15] + true_x[15];
   out_7108109453901944979[16] = -nom_x[16] + true_x[16];
   out_7108109453901944979[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5860637326007127590) {
   out_5860637326007127590[0] = 1.0;
   out_5860637326007127590[1] = 0.0;
   out_5860637326007127590[2] = 0.0;
   out_5860637326007127590[3] = 0.0;
   out_5860637326007127590[4] = 0.0;
   out_5860637326007127590[5] = 0.0;
   out_5860637326007127590[6] = 0.0;
   out_5860637326007127590[7] = 0.0;
   out_5860637326007127590[8] = 0.0;
   out_5860637326007127590[9] = 0.0;
   out_5860637326007127590[10] = 0.0;
   out_5860637326007127590[11] = 0.0;
   out_5860637326007127590[12] = 0.0;
   out_5860637326007127590[13] = 0.0;
   out_5860637326007127590[14] = 0.0;
   out_5860637326007127590[15] = 0.0;
   out_5860637326007127590[16] = 0.0;
   out_5860637326007127590[17] = 0.0;
   out_5860637326007127590[18] = 0.0;
   out_5860637326007127590[19] = 1.0;
   out_5860637326007127590[20] = 0.0;
   out_5860637326007127590[21] = 0.0;
   out_5860637326007127590[22] = 0.0;
   out_5860637326007127590[23] = 0.0;
   out_5860637326007127590[24] = 0.0;
   out_5860637326007127590[25] = 0.0;
   out_5860637326007127590[26] = 0.0;
   out_5860637326007127590[27] = 0.0;
   out_5860637326007127590[28] = 0.0;
   out_5860637326007127590[29] = 0.0;
   out_5860637326007127590[30] = 0.0;
   out_5860637326007127590[31] = 0.0;
   out_5860637326007127590[32] = 0.0;
   out_5860637326007127590[33] = 0.0;
   out_5860637326007127590[34] = 0.0;
   out_5860637326007127590[35] = 0.0;
   out_5860637326007127590[36] = 0.0;
   out_5860637326007127590[37] = 0.0;
   out_5860637326007127590[38] = 1.0;
   out_5860637326007127590[39] = 0.0;
   out_5860637326007127590[40] = 0.0;
   out_5860637326007127590[41] = 0.0;
   out_5860637326007127590[42] = 0.0;
   out_5860637326007127590[43] = 0.0;
   out_5860637326007127590[44] = 0.0;
   out_5860637326007127590[45] = 0.0;
   out_5860637326007127590[46] = 0.0;
   out_5860637326007127590[47] = 0.0;
   out_5860637326007127590[48] = 0.0;
   out_5860637326007127590[49] = 0.0;
   out_5860637326007127590[50] = 0.0;
   out_5860637326007127590[51] = 0.0;
   out_5860637326007127590[52] = 0.0;
   out_5860637326007127590[53] = 0.0;
   out_5860637326007127590[54] = 0.0;
   out_5860637326007127590[55] = 0.0;
   out_5860637326007127590[56] = 0.0;
   out_5860637326007127590[57] = 1.0;
   out_5860637326007127590[58] = 0.0;
   out_5860637326007127590[59] = 0.0;
   out_5860637326007127590[60] = 0.0;
   out_5860637326007127590[61] = 0.0;
   out_5860637326007127590[62] = 0.0;
   out_5860637326007127590[63] = 0.0;
   out_5860637326007127590[64] = 0.0;
   out_5860637326007127590[65] = 0.0;
   out_5860637326007127590[66] = 0.0;
   out_5860637326007127590[67] = 0.0;
   out_5860637326007127590[68] = 0.0;
   out_5860637326007127590[69] = 0.0;
   out_5860637326007127590[70] = 0.0;
   out_5860637326007127590[71] = 0.0;
   out_5860637326007127590[72] = 0.0;
   out_5860637326007127590[73] = 0.0;
   out_5860637326007127590[74] = 0.0;
   out_5860637326007127590[75] = 0.0;
   out_5860637326007127590[76] = 1.0;
   out_5860637326007127590[77] = 0.0;
   out_5860637326007127590[78] = 0.0;
   out_5860637326007127590[79] = 0.0;
   out_5860637326007127590[80] = 0.0;
   out_5860637326007127590[81] = 0.0;
   out_5860637326007127590[82] = 0.0;
   out_5860637326007127590[83] = 0.0;
   out_5860637326007127590[84] = 0.0;
   out_5860637326007127590[85] = 0.0;
   out_5860637326007127590[86] = 0.0;
   out_5860637326007127590[87] = 0.0;
   out_5860637326007127590[88] = 0.0;
   out_5860637326007127590[89] = 0.0;
   out_5860637326007127590[90] = 0.0;
   out_5860637326007127590[91] = 0.0;
   out_5860637326007127590[92] = 0.0;
   out_5860637326007127590[93] = 0.0;
   out_5860637326007127590[94] = 0.0;
   out_5860637326007127590[95] = 1.0;
   out_5860637326007127590[96] = 0.0;
   out_5860637326007127590[97] = 0.0;
   out_5860637326007127590[98] = 0.0;
   out_5860637326007127590[99] = 0.0;
   out_5860637326007127590[100] = 0.0;
   out_5860637326007127590[101] = 0.0;
   out_5860637326007127590[102] = 0.0;
   out_5860637326007127590[103] = 0.0;
   out_5860637326007127590[104] = 0.0;
   out_5860637326007127590[105] = 0.0;
   out_5860637326007127590[106] = 0.0;
   out_5860637326007127590[107] = 0.0;
   out_5860637326007127590[108] = 0.0;
   out_5860637326007127590[109] = 0.0;
   out_5860637326007127590[110] = 0.0;
   out_5860637326007127590[111] = 0.0;
   out_5860637326007127590[112] = 0.0;
   out_5860637326007127590[113] = 0.0;
   out_5860637326007127590[114] = 1.0;
   out_5860637326007127590[115] = 0.0;
   out_5860637326007127590[116] = 0.0;
   out_5860637326007127590[117] = 0.0;
   out_5860637326007127590[118] = 0.0;
   out_5860637326007127590[119] = 0.0;
   out_5860637326007127590[120] = 0.0;
   out_5860637326007127590[121] = 0.0;
   out_5860637326007127590[122] = 0.0;
   out_5860637326007127590[123] = 0.0;
   out_5860637326007127590[124] = 0.0;
   out_5860637326007127590[125] = 0.0;
   out_5860637326007127590[126] = 0.0;
   out_5860637326007127590[127] = 0.0;
   out_5860637326007127590[128] = 0.0;
   out_5860637326007127590[129] = 0.0;
   out_5860637326007127590[130] = 0.0;
   out_5860637326007127590[131] = 0.0;
   out_5860637326007127590[132] = 0.0;
   out_5860637326007127590[133] = 1.0;
   out_5860637326007127590[134] = 0.0;
   out_5860637326007127590[135] = 0.0;
   out_5860637326007127590[136] = 0.0;
   out_5860637326007127590[137] = 0.0;
   out_5860637326007127590[138] = 0.0;
   out_5860637326007127590[139] = 0.0;
   out_5860637326007127590[140] = 0.0;
   out_5860637326007127590[141] = 0.0;
   out_5860637326007127590[142] = 0.0;
   out_5860637326007127590[143] = 0.0;
   out_5860637326007127590[144] = 0.0;
   out_5860637326007127590[145] = 0.0;
   out_5860637326007127590[146] = 0.0;
   out_5860637326007127590[147] = 0.0;
   out_5860637326007127590[148] = 0.0;
   out_5860637326007127590[149] = 0.0;
   out_5860637326007127590[150] = 0.0;
   out_5860637326007127590[151] = 0.0;
   out_5860637326007127590[152] = 1.0;
   out_5860637326007127590[153] = 0.0;
   out_5860637326007127590[154] = 0.0;
   out_5860637326007127590[155] = 0.0;
   out_5860637326007127590[156] = 0.0;
   out_5860637326007127590[157] = 0.0;
   out_5860637326007127590[158] = 0.0;
   out_5860637326007127590[159] = 0.0;
   out_5860637326007127590[160] = 0.0;
   out_5860637326007127590[161] = 0.0;
   out_5860637326007127590[162] = 0.0;
   out_5860637326007127590[163] = 0.0;
   out_5860637326007127590[164] = 0.0;
   out_5860637326007127590[165] = 0.0;
   out_5860637326007127590[166] = 0.0;
   out_5860637326007127590[167] = 0.0;
   out_5860637326007127590[168] = 0.0;
   out_5860637326007127590[169] = 0.0;
   out_5860637326007127590[170] = 0.0;
   out_5860637326007127590[171] = 1.0;
   out_5860637326007127590[172] = 0.0;
   out_5860637326007127590[173] = 0.0;
   out_5860637326007127590[174] = 0.0;
   out_5860637326007127590[175] = 0.0;
   out_5860637326007127590[176] = 0.0;
   out_5860637326007127590[177] = 0.0;
   out_5860637326007127590[178] = 0.0;
   out_5860637326007127590[179] = 0.0;
   out_5860637326007127590[180] = 0.0;
   out_5860637326007127590[181] = 0.0;
   out_5860637326007127590[182] = 0.0;
   out_5860637326007127590[183] = 0.0;
   out_5860637326007127590[184] = 0.0;
   out_5860637326007127590[185] = 0.0;
   out_5860637326007127590[186] = 0.0;
   out_5860637326007127590[187] = 0.0;
   out_5860637326007127590[188] = 0.0;
   out_5860637326007127590[189] = 0.0;
   out_5860637326007127590[190] = 1.0;
   out_5860637326007127590[191] = 0.0;
   out_5860637326007127590[192] = 0.0;
   out_5860637326007127590[193] = 0.0;
   out_5860637326007127590[194] = 0.0;
   out_5860637326007127590[195] = 0.0;
   out_5860637326007127590[196] = 0.0;
   out_5860637326007127590[197] = 0.0;
   out_5860637326007127590[198] = 0.0;
   out_5860637326007127590[199] = 0.0;
   out_5860637326007127590[200] = 0.0;
   out_5860637326007127590[201] = 0.0;
   out_5860637326007127590[202] = 0.0;
   out_5860637326007127590[203] = 0.0;
   out_5860637326007127590[204] = 0.0;
   out_5860637326007127590[205] = 0.0;
   out_5860637326007127590[206] = 0.0;
   out_5860637326007127590[207] = 0.0;
   out_5860637326007127590[208] = 0.0;
   out_5860637326007127590[209] = 1.0;
   out_5860637326007127590[210] = 0.0;
   out_5860637326007127590[211] = 0.0;
   out_5860637326007127590[212] = 0.0;
   out_5860637326007127590[213] = 0.0;
   out_5860637326007127590[214] = 0.0;
   out_5860637326007127590[215] = 0.0;
   out_5860637326007127590[216] = 0.0;
   out_5860637326007127590[217] = 0.0;
   out_5860637326007127590[218] = 0.0;
   out_5860637326007127590[219] = 0.0;
   out_5860637326007127590[220] = 0.0;
   out_5860637326007127590[221] = 0.0;
   out_5860637326007127590[222] = 0.0;
   out_5860637326007127590[223] = 0.0;
   out_5860637326007127590[224] = 0.0;
   out_5860637326007127590[225] = 0.0;
   out_5860637326007127590[226] = 0.0;
   out_5860637326007127590[227] = 0.0;
   out_5860637326007127590[228] = 1.0;
   out_5860637326007127590[229] = 0.0;
   out_5860637326007127590[230] = 0.0;
   out_5860637326007127590[231] = 0.0;
   out_5860637326007127590[232] = 0.0;
   out_5860637326007127590[233] = 0.0;
   out_5860637326007127590[234] = 0.0;
   out_5860637326007127590[235] = 0.0;
   out_5860637326007127590[236] = 0.0;
   out_5860637326007127590[237] = 0.0;
   out_5860637326007127590[238] = 0.0;
   out_5860637326007127590[239] = 0.0;
   out_5860637326007127590[240] = 0.0;
   out_5860637326007127590[241] = 0.0;
   out_5860637326007127590[242] = 0.0;
   out_5860637326007127590[243] = 0.0;
   out_5860637326007127590[244] = 0.0;
   out_5860637326007127590[245] = 0.0;
   out_5860637326007127590[246] = 0.0;
   out_5860637326007127590[247] = 1.0;
   out_5860637326007127590[248] = 0.0;
   out_5860637326007127590[249] = 0.0;
   out_5860637326007127590[250] = 0.0;
   out_5860637326007127590[251] = 0.0;
   out_5860637326007127590[252] = 0.0;
   out_5860637326007127590[253] = 0.0;
   out_5860637326007127590[254] = 0.0;
   out_5860637326007127590[255] = 0.0;
   out_5860637326007127590[256] = 0.0;
   out_5860637326007127590[257] = 0.0;
   out_5860637326007127590[258] = 0.0;
   out_5860637326007127590[259] = 0.0;
   out_5860637326007127590[260] = 0.0;
   out_5860637326007127590[261] = 0.0;
   out_5860637326007127590[262] = 0.0;
   out_5860637326007127590[263] = 0.0;
   out_5860637326007127590[264] = 0.0;
   out_5860637326007127590[265] = 0.0;
   out_5860637326007127590[266] = 1.0;
   out_5860637326007127590[267] = 0.0;
   out_5860637326007127590[268] = 0.0;
   out_5860637326007127590[269] = 0.0;
   out_5860637326007127590[270] = 0.0;
   out_5860637326007127590[271] = 0.0;
   out_5860637326007127590[272] = 0.0;
   out_5860637326007127590[273] = 0.0;
   out_5860637326007127590[274] = 0.0;
   out_5860637326007127590[275] = 0.0;
   out_5860637326007127590[276] = 0.0;
   out_5860637326007127590[277] = 0.0;
   out_5860637326007127590[278] = 0.0;
   out_5860637326007127590[279] = 0.0;
   out_5860637326007127590[280] = 0.0;
   out_5860637326007127590[281] = 0.0;
   out_5860637326007127590[282] = 0.0;
   out_5860637326007127590[283] = 0.0;
   out_5860637326007127590[284] = 0.0;
   out_5860637326007127590[285] = 1.0;
   out_5860637326007127590[286] = 0.0;
   out_5860637326007127590[287] = 0.0;
   out_5860637326007127590[288] = 0.0;
   out_5860637326007127590[289] = 0.0;
   out_5860637326007127590[290] = 0.0;
   out_5860637326007127590[291] = 0.0;
   out_5860637326007127590[292] = 0.0;
   out_5860637326007127590[293] = 0.0;
   out_5860637326007127590[294] = 0.0;
   out_5860637326007127590[295] = 0.0;
   out_5860637326007127590[296] = 0.0;
   out_5860637326007127590[297] = 0.0;
   out_5860637326007127590[298] = 0.0;
   out_5860637326007127590[299] = 0.0;
   out_5860637326007127590[300] = 0.0;
   out_5860637326007127590[301] = 0.0;
   out_5860637326007127590[302] = 0.0;
   out_5860637326007127590[303] = 0.0;
   out_5860637326007127590[304] = 1.0;
   out_5860637326007127590[305] = 0.0;
   out_5860637326007127590[306] = 0.0;
   out_5860637326007127590[307] = 0.0;
   out_5860637326007127590[308] = 0.0;
   out_5860637326007127590[309] = 0.0;
   out_5860637326007127590[310] = 0.0;
   out_5860637326007127590[311] = 0.0;
   out_5860637326007127590[312] = 0.0;
   out_5860637326007127590[313] = 0.0;
   out_5860637326007127590[314] = 0.0;
   out_5860637326007127590[315] = 0.0;
   out_5860637326007127590[316] = 0.0;
   out_5860637326007127590[317] = 0.0;
   out_5860637326007127590[318] = 0.0;
   out_5860637326007127590[319] = 0.0;
   out_5860637326007127590[320] = 0.0;
   out_5860637326007127590[321] = 0.0;
   out_5860637326007127590[322] = 0.0;
   out_5860637326007127590[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2642635763429880619) {
   out_2642635763429880619[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2642635763429880619[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2642635763429880619[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2642635763429880619[3] = dt*state[12] + state[3];
   out_2642635763429880619[4] = dt*state[13] + state[4];
   out_2642635763429880619[5] = dt*state[14] + state[5];
   out_2642635763429880619[6] = state[6];
   out_2642635763429880619[7] = state[7];
   out_2642635763429880619[8] = state[8];
   out_2642635763429880619[9] = state[9];
   out_2642635763429880619[10] = state[10];
   out_2642635763429880619[11] = state[11];
   out_2642635763429880619[12] = state[12];
   out_2642635763429880619[13] = state[13];
   out_2642635763429880619[14] = state[14];
   out_2642635763429880619[15] = state[15];
   out_2642635763429880619[16] = state[16];
   out_2642635763429880619[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3216622342893282823) {
   out_3216622342893282823[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3216622342893282823[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3216622342893282823[2] = 0;
   out_3216622342893282823[3] = 0;
   out_3216622342893282823[4] = 0;
   out_3216622342893282823[5] = 0;
   out_3216622342893282823[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3216622342893282823[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3216622342893282823[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3216622342893282823[9] = 0;
   out_3216622342893282823[10] = 0;
   out_3216622342893282823[11] = 0;
   out_3216622342893282823[12] = 0;
   out_3216622342893282823[13] = 0;
   out_3216622342893282823[14] = 0;
   out_3216622342893282823[15] = 0;
   out_3216622342893282823[16] = 0;
   out_3216622342893282823[17] = 0;
   out_3216622342893282823[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3216622342893282823[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3216622342893282823[20] = 0;
   out_3216622342893282823[21] = 0;
   out_3216622342893282823[22] = 0;
   out_3216622342893282823[23] = 0;
   out_3216622342893282823[24] = 0;
   out_3216622342893282823[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3216622342893282823[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3216622342893282823[27] = 0;
   out_3216622342893282823[28] = 0;
   out_3216622342893282823[29] = 0;
   out_3216622342893282823[30] = 0;
   out_3216622342893282823[31] = 0;
   out_3216622342893282823[32] = 0;
   out_3216622342893282823[33] = 0;
   out_3216622342893282823[34] = 0;
   out_3216622342893282823[35] = 0;
   out_3216622342893282823[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3216622342893282823[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3216622342893282823[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3216622342893282823[39] = 0;
   out_3216622342893282823[40] = 0;
   out_3216622342893282823[41] = 0;
   out_3216622342893282823[42] = 0;
   out_3216622342893282823[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3216622342893282823[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3216622342893282823[45] = 0;
   out_3216622342893282823[46] = 0;
   out_3216622342893282823[47] = 0;
   out_3216622342893282823[48] = 0;
   out_3216622342893282823[49] = 0;
   out_3216622342893282823[50] = 0;
   out_3216622342893282823[51] = 0;
   out_3216622342893282823[52] = 0;
   out_3216622342893282823[53] = 0;
   out_3216622342893282823[54] = 0;
   out_3216622342893282823[55] = 0;
   out_3216622342893282823[56] = 0;
   out_3216622342893282823[57] = 1;
   out_3216622342893282823[58] = 0;
   out_3216622342893282823[59] = 0;
   out_3216622342893282823[60] = 0;
   out_3216622342893282823[61] = 0;
   out_3216622342893282823[62] = 0;
   out_3216622342893282823[63] = 0;
   out_3216622342893282823[64] = 0;
   out_3216622342893282823[65] = 0;
   out_3216622342893282823[66] = dt;
   out_3216622342893282823[67] = 0;
   out_3216622342893282823[68] = 0;
   out_3216622342893282823[69] = 0;
   out_3216622342893282823[70] = 0;
   out_3216622342893282823[71] = 0;
   out_3216622342893282823[72] = 0;
   out_3216622342893282823[73] = 0;
   out_3216622342893282823[74] = 0;
   out_3216622342893282823[75] = 0;
   out_3216622342893282823[76] = 1;
   out_3216622342893282823[77] = 0;
   out_3216622342893282823[78] = 0;
   out_3216622342893282823[79] = 0;
   out_3216622342893282823[80] = 0;
   out_3216622342893282823[81] = 0;
   out_3216622342893282823[82] = 0;
   out_3216622342893282823[83] = 0;
   out_3216622342893282823[84] = 0;
   out_3216622342893282823[85] = dt;
   out_3216622342893282823[86] = 0;
   out_3216622342893282823[87] = 0;
   out_3216622342893282823[88] = 0;
   out_3216622342893282823[89] = 0;
   out_3216622342893282823[90] = 0;
   out_3216622342893282823[91] = 0;
   out_3216622342893282823[92] = 0;
   out_3216622342893282823[93] = 0;
   out_3216622342893282823[94] = 0;
   out_3216622342893282823[95] = 1;
   out_3216622342893282823[96] = 0;
   out_3216622342893282823[97] = 0;
   out_3216622342893282823[98] = 0;
   out_3216622342893282823[99] = 0;
   out_3216622342893282823[100] = 0;
   out_3216622342893282823[101] = 0;
   out_3216622342893282823[102] = 0;
   out_3216622342893282823[103] = 0;
   out_3216622342893282823[104] = dt;
   out_3216622342893282823[105] = 0;
   out_3216622342893282823[106] = 0;
   out_3216622342893282823[107] = 0;
   out_3216622342893282823[108] = 0;
   out_3216622342893282823[109] = 0;
   out_3216622342893282823[110] = 0;
   out_3216622342893282823[111] = 0;
   out_3216622342893282823[112] = 0;
   out_3216622342893282823[113] = 0;
   out_3216622342893282823[114] = 1;
   out_3216622342893282823[115] = 0;
   out_3216622342893282823[116] = 0;
   out_3216622342893282823[117] = 0;
   out_3216622342893282823[118] = 0;
   out_3216622342893282823[119] = 0;
   out_3216622342893282823[120] = 0;
   out_3216622342893282823[121] = 0;
   out_3216622342893282823[122] = 0;
   out_3216622342893282823[123] = 0;
   out_3216622342893282823[124] = 0;
   out_3216622342893282823[125] = 0;
   out_3216622342893282823[126] = 0;
   out_3216622342893282823[127] = 0;
   out_3216622342893282823[128] = 0;
   out_3216622342893282823[129] = 0;
   out_3216622342893282823[130] = 0;
   out_3216622342893282823[131] = 0;
   out_3216622342893282823[132] = 0;
   out_3216622342893282823[133] = 1;
   out_3216622342893282823[134] = 0;
   out_3216622342893282823[135] = 0;
   out_3216622342893282823[136] = 0;
   out_3216622342893282823[137] = 0;
   out_3216622342893282823[138] = 0;
   out_3216622342893282823[139] = 0;
   out_3216622342893282823[140] = 0;
   out_3216622342893282823[141] = 0;
   out_3216622342893282823[142] = 0;
   out_3216622342893282823[143] = 0;
   out_3216622342893282823[144] = 0;
   out_3216622342893282823[145] = 0;
   out_3216622342893282823[146] = 0;
   out_3216622342893282823[147] = 0;
   out_3216622342893282823[148] = 0;
   out_3216622342893282823[149] = 0;
   out_3216622342893282823[150] = 0;
   out_3216622342893282823[151] = 0;
   out_3216622342893282823[152] = 1;
   out_3216622342893282823[153] = 0;
   out_3216622342893282823[154] = 0;
   out_3216622342893282823[155] = 0;
   out_3216622342893282823[156] = 0;
   out_3216622342893282823[157] = 0;
   out_3216622342893282823[158] = 0;
   out_3216622342893282823[159] = 0;
   out_3216622342893282823[160] = 0;
   out_3216622342893282823[161] = 0;
   out_3216622342893282823[162] = 0;
   out_3216622342893282823[163] = 0;
   out_3216622342893282823[164] = 0;
   out_3216622342893282823[165] = 0;
   out_3216622342893282823[166] = 0;
   out_3216622342893282823[167] = 0;
   out_3216622342893282823[168] = 0;
   out_3216622342893282823[169] = 0;
   out_3216622342893282823[170] = 0;
   out_3216622342893282823[171] = 1;
   out_3216622342893282823[172] = 0;
   out_3216622342893282823[173] = 0;
   out_3216622342893282823[174] = 0;
   out_3216622342893282823[175] = 0;
   out_3216622342893282823[176] = 0;
   out_3216622342893282823[177] = 0;
   out_3216622342893282823[178] = 0;
   out_3216622342893282823[179] = 0;
   out_3216622342893282823[180] = 0;
   out_3216622342893282823[181] = 0;
   out_3216622342893282823[182] = 0;
   out_3216622342893282823[183] = 0;
   out_3216622342893282823[184] = 0;
   out_3216622342893282823[185] = 0;
   out_3216622342893282823[186] = 0;
   out_3216622342893282823[187] = 0;
   out_3216622342893282823[188] = 0;
   out_3216622342893282823[189] = 0;
   out_3216622342893282823[190] = 1;
   out_3216622342893282823[191] = 0;
   out_3216622342893282823[192] = 0;
   out_3216622342893282823[193] = 0;
   out_3216622342893282823[194] = 0;
   out_3216622342893282823[195] = 0;
   out_3216622342893282823[196] = 0;
   out_3216622342893282823[197] = 0;
   out_3216622342893282823[198] = 0;
   out_3216622342893282823[199] = 0;
   out_3216622342893282823[200] = 0;
   out_3216622342893282823[201] = 0;
   out_3216622342893282823[202] = 0;
   out_3216622342893282823[203] = 0;
   out_3216622342893282823[204] = 0;
   out_3216622342893282823[205] = 0;
   out_3216622342893282823[206] = 0;
   out_3216622342893282823[207] = 0;
   out_3216622342893282823[208] = 0;
   out_3216622342893282823[209] = 1;
   out_3216622342893282823[210] = 0;
   out_3216622342893282823[211] = 0;
   out_3216622342893282823[212] = 0;
   out_3216622342893282823[213] = 0;
   out_3216622342893282823[214] = 0;
   out_3216622342893282823[215] = 0;
   out_3216622342893282823[216] = 0;
   out_3216622342893282823[217] = 0;
   out_3216622342893282823[218] = 0;
   out_3216622342893282823[219] = 0;
   out_3216622342893282823[220] = 0;
   out_3216622342893282823[221] = 0;
   out_3216622342893282823[222] = 0;
   out_3216622342893282823[223] = 0;
   out_3216622342893282823[224] = 0;
   out_3216622342893282823[225] = 0;
   out_3216622342893282823[226] = 0;
   out_3216622342893282823[227] = 0;
   out_3216622342893282823[228] = 1;
   out_3216622342893282823[229] = 0;
   out_3216622342893282823[230] = 0;
   out_3216622342893282823[231] = 0;
   out_3216622342893282823[232] = 0;
   out_3216622342893282823[233] = 0;
   out_3216622342893282823[234] = 0;
   out_3216622342893282823[235] = 0;
   out_3216622342893282823[236] = 0;
   out_3216622342893282823[237] = 0;
   out_3216622342893282823[238] = 0;
   out_3216622342893282823[239] = 0;
   out_3216622342893282823[240] = 0;
   out_3216622342893282823[241] = 0;
   out_3216622342893282823[242] = 0;
   out_3216622342893282823[243] = 0;
   out_3216622342893282823[244] = 0;
   out_3216622342893282823[245] = 0;
   out_3216622342893282823[246] = 0;
   out_3216622342893282823[247] = 1;
   out_3216622342893282823[248] = 0;
   out_3216622342893282823[249] = 0;
   out_3216622342893282823[250] = 0;
   out_3216622342893282823[251] = 0;
   out_3216622342893282823[252] = 0;
   out_3216622342893282823[253] = 0;
   out_3216622342893282823[254] = 0;
   out_3216622342893282823[255] = 0;
   out_3216622342893282823[256] = 0;
   out_3216622342893282823[257] = 0;
   out_3216622342893282823[258] = 0;
   out_3216622342893282823[259] = 0;
   out_3216622342893282823[260] = 0;
   out_3216622342893282823[261] = 0;
   out_3216622342893282823[262] = 0;
   out_3216622342893282823[263] = 0;
   out_3216622342893282823[264] = 0;
   out_3216622342893282823[265] = 0;
   out_3216622342893282823[266] = 1;
   out_3216622342893282823[267] = 0;
   out_3216622342893282823[268] = 0;
   out_3216622342893282823[269] = 0;
   out_3216622342893282823[270] = 0;
   out_3216622342893282823[271] = 0;
   out_3216622342893282823[272] = 0;
   out_3216622342893282823[273] = 0;
   out_3216622342893282823[274] = 0;
   out_3216622342893282823[275] = 0;
   out_3216622342893282823[276] = 0;
   out_3216622342893282823[277] = 0;
   out_3216622342893282823[278] = 0;
   out_3216622342893282823[279] = 0;
   out_3216622342893282823[280] = 0;
   out_3216622342893282823[281] = 0;
   out_3216622342893282823[282] = 0;
   out_3216622342893282823[283] = 0;
   out_3216622342893282823[284] = 0;
   out_3216622342893282823[285] = 1;
   out_3216622342893282823[286] = 0;
   out_3216622342893282823[287] = 0;
   out_3216622342893282823[288] = 0;
   out_3216622342893282823[289] = 0;
   out_3216622342893282823[290] = 0;
   out_3216622342893282823[291] = 0;
   out_3216622342893282823[292] = 0;
   out_3216622342893282823[293] = 0;
   out_3216622342893282823[294] = 0;
   out_3216622342893282823[295] = 0;
   out_3216622342893282823[296] = 0;
   out_3216622342893282823[297] = 0;
   out_3216622342893282823[298] = 0;
   out_3216622342893282823[299] = 0;
   out_3216622342893282823[300] = 0;
   out_3216622342893282823[301] = 0;
   out_3216622342893282823[302] = 0;
   out_3216622342893282823[303] = 0;
   out_3216622342893282823[304] = 1;
   out_3216622342893282823[305] = 0;
   out_3216622342893282823[306] = 0;
   out_3216622342893282823[307] = 0;
   out_3216622342893282823[308] = 0;
   out_3216622342893282823[309] = 0;
   out_3216622342893282823[310] = 0;
   out_3216622342893282823[311] = 0;
   out_3216622342893282823[312] = 0;
   out_3216622342893282823[313] = 0;
   out_3216622342893282823[314] = 0;
   out_3216622342893282823[315] = 0;
   out_3216622342893282823[316] = 0;
   out_3216622342893282823[317] = 0;
   out_3216622342893282823[318] = 0;
   out_3216622342893282823[319] = 0;
   out_3216622342893282823[320] = 0;
   out_3216622342893282823[321] = 0;
   out_3216622342893282823[322] = 0;
   out_3216622342893282823[323] = 1;
}
void h_4(double *state, double *unused, double *out_4623240170406520960) {
   out_4623240170406520960[0] = state[6] + state[9];
   out_4623240170406520960[1] = state[7] + state[10];
   out_4623240170406520960[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3083724340050693752) {
   out_3083724340050693752[0] = 0;
   out_3083724340050693752[1] = 0;
   out_3083724340050693752[2] = 0;
   out_3083724340050693752[3] = 0;
   out_3083724340050693752[4] = 0;
   out_3083724340050693752[5] = 0;
   out_3083724340050693752[6] = 1;
   out_3083724340050693752[7] = 0;
   out_3083724340050693752[8] = 0;
   out_3083724340050693752[9] = 1;
   out_3083724340050693752[10] = 0;
   out_3083724340050693752[11] = 0;
   out_3083724340050693752[12] = 0;
   out_3083724340050693752[13] = 0;
   out_3083724340050693752[14] = 0;
   out_3083724340050693752[15] = 0;
   out_3083724340050693752[16] = 0;
   out_3083724340050693752[17] = 0;
   out_3083724340050693752[18] = 0;
   out_3083724340050693752[19] = 0;
   out_3083724340050693752[20] = 0;
   out_3083724340050693752[21] = 0;
   out_3083724340050693752[22] = 0;
   out_3083724340050693752[23] = 0;
   out_3083724340050693752[24] = 0;
   out_3083724340050693752[25] = 1;
   out_3083724340050693752[26] = 0;
   out_3083724340050693752[27] = 0;
   out_3083724340050693752[28] = 1;
   out_3083724340050693752[29] = 0;
   out_3083724340050693752[30] = 0;
   out_3083724340050693752[31] = 0;
   out_3083724340050693752[32] = 0;
   out_3083724340050693752[33] = 0;
   out_3083724340050693752[34] = 0;
   out_3083724340050693752[35] = 0;
   out_3083724340050693752[36] = 0;
   out_3083724340050693752[37] = 0;
   out_3083724340050693752[38] = 0;
   out_3083724340050693752[39] = 0;
   out_3083724340050693752[40] = 0;
   out_3083724340050693752[41] = 0;
   out_3083724340050693752[42] = 0;
   out_3083724340050693752[43] = 0;
   out_3083724340050693752[44] = 1;
   out_3083724340050693752[45] = 0;
   out_3083724340050693752[46] = 0;
   out_3083724340050693752[47] = 1;
   out_3083724340050693752[48] = 0;
   out_3083724340050693752[49] = 0;
   out_3083724340050693752[50] = 0;
   out_3083724340050693752[51] = 0;
   out_3083724340050693752[52] = 0;
   out_3083724340050693752[53] = 0;
}
void h_10(double *state, double *unused, double *out_7228063894277699179) {
   out_7228063894277699179[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7228063894277699179[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7228063894277699179[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3730352189753349300) {
   out_3730352189753349300[0] = 0;
   out_3730352189753349300[1] = 9.8100000000000005*cos(state[1]);
   out_3730352189753349300[2] = 0;
   out_3730352189753349300[3] = 0;
   out_3730352189753349300[4] = -state[8];
   out_3730352189753349300[5] = state[7];
   out_3730352189753349300[6] = 0;
   out_3730352189753349300[7] = state[5];
   out_3730352189753349300[8] = -state[4];
   out_3730352189753349300[9] = 0;
   out_3730352189753349300[10] = 0;
   out_3730352189753349300[11] = 0;
   out_3730352189753349300[12] = 1;
   out_3730352189753349300[13] = 0;
   out_3730352189753349300[14] = 0;
   out_3730352189753349300[15] = 1;
   out_3730352189753349300[16] = 0;
   out_3730352189753349300[17] = 0;
   out_3730352189753349300[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3730352189753349300[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3730352189753349300[20] = 0;
   out_3730352189753349300[21] = state[8];
   out_3730352189753349300[22] = 0;
   out_3730352189753349300[23] = -state[6];
   out_3730352189753349300[24] = -state[5];
   out_3730352189753349300[25] = 0;
   out_3730352189753349300[26] = state[3];
   out_3730352189753349300[27] = 0;
   out_3730352189753349300[28] = 0;
   out_3730352189753349300[29] = 0;
   out_3730352189753349300[30] = 0;
   out_3730352189753349300[31] = 1;
   out_3730352189753349300[32] = 0;
   out_3730352189753349300[33] = 0;
   out_3730352189753349300[34] = 1;
   out_3730352189753349300[35] = 0;
   out_3730352189753349300[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3730352189753349300[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3730352189753349300[38] = 0;
   out_3730352189753349300[39] = -state[7];
   out_3730352189753349300[40] = state[6];
   out_3730352189753349300[41] = 0;
   out_3730352189753349300[42] = state[4];
   out_3730352189753349300[43] = -state[3];
   out_3730352189753349300[44] = 0;
   out_3730352189753349300[45] = 0;
   out_3730352189753349300[46] = 0;
   out_3730352189753349300[47] = 0;
   out_3730352189753349300[48] = 0;
   out_3730352189753349300[49] = 0;
   out_3730352189753349300[50] = 1;
   out_3730352189753349300[51] = 0;
   out_3730352189753349300[52] = 0;
   out_3730352189753349300[53] = 1;
}
void h_13(double *state, double *unused, double *out_2009578574573568644) {
   out_2009578574573568644[0] = state[3];
   out_2009578574573568644[1] = state[4];
   out_2009578574573568644[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6917479803353217776) {
   out_6917479803353217776[0] = 0;
   out_6917479803353217776[1] = 0;
   out_6917479803353217776[2] = 0;
   out_6917479803353217776[3] = 1;
   out_6917479803353217776[4] = 0;
   out_6917479803353217776[5] = 0;
   out_6917479803353217776[6] = 0;
   out_6917479803353217776[7] = 0;
   out_6917479803353217776[8] = 0;
   out_6917479803353217776[9] = 0;
   out_6917479803353217776[10] = 0;
   out_6917479803353217776[11] = 0;
   out_6917479803353217776[12] = 0;
   out_6917479803353217776[13] = 0;
   out_6917479803353217776[14] = 0;
   out_6917479803353217776[15] = 0;
   out_6917479803353217776[16] = 0;
   out_6917479803353217776[17] = 0;
   out_6917479803353217776[18] = 0;
   out_6917479803353217776[19] = 0;
   out_6917479803353217776[20] = 0;
   out_6917479803353217776[21] = 0;
   out_6917479803353217776[22] = 1;
   out_6917479803353217776[23] = 0;
   out_6917479803353217776[24] = 0;
   out_6917479803353217776[25] = 0;
   out_6917479803353217776[26] = 0;
   out_6917479803353217776[27] = 0;
   out_6917479803353217776[28] = 0;
   out_6917479803353217776[29] = 0;
   out_6917479803353217776[30] = 0;
   out_6917479803353217776[31] = 0;
   out_6917479803353217776[32] = 0;
   out_6917479803353217776[33] = 0;
   out_6917479803353217776[34] = 0;
   out_6917479803353217776[35] = 0;
   out_6917479803353217776[36] = 0;
   out_6917479803353217776[37] = 0;
   out_6917479803353217776[38] = 0;
   out_6917479803353217776[39] = 0;
   out_6917479803353217776[40] = 0;
   out_6917479803353217776[41] = 1;
   out_6917479803353217776[42] = 0;
   out_6917479803353217776[43] = 0;
   out_6917479803353217776[44] = 0;
   out_6917479803353217776[45] = 0;
   out_6917479803353217776[46] = 0;
   out_6917479803353217776[47] = 0;
   out_6917479803353217776[48] = 0;
   out_6917479803353217776[49] = 0;
   out_6917479803353217776[50] = 0;
   out_6917479803353217776[51] = 0;
   out_6917479803353217776[52] = 0;
   out_6917479803353217776[53] = 0;
}
void h_14(double *state, double *unused, double *out_1894615156720948793) {
   out_1894615156720948793[0] = state[6];
   out_1894615156720948793[1] = state[7];
   out_1894615156720948793[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6166512772346066048) {
   out_6166512772346066048[0] = 0;
   out_6166512772346066048[1] = 0;
   out_6166512772346066048[2] = 0;
   out_6166512772346066048[3] = 0;
   out_6166512772346066048[4] = 0;
   out_6166512772346066048[5] = 0;
   out_6166512772346066048[6] = 1;
   out_6166512772346066048[7] = 0;
   out_6166512772346066048[8] = 0;
   out_6166512772346066048[9] = 0;
   out_6166512772346066048[10] = 0;
   out_6166512772346066048[11] = 0;
   out_6166512772346066048[12] = 0;
   out_6166512772346066048[13] = 0;
   out_6166512772346066048[14] = 0;
   out_6166512772346066048[15] = 0;
   out_6166512772346066048[16] = 0;
   out_6166512772346066048[17] = 0;
   out_6166512772346066048[18] = 0;
   out_6166512772346066048[19] = 0;
   out_6166512772346066048[20] = 0;
   out_6166512772346066048[21] = 0;
   out_6166512772346066048[22] = 0;
   out_6166512772346066048[23] = 0;
   out_6166512772346066048[24] = 0;
   out_6166512772346066048[25] = 1;
   out_6166512772346066048[26] = 0;
   out_6166512772346066048[27] = 0;
   out_6166512772346066048[28] = 0;
   out_6166512772346066048[29] = 0;
   out_6166512772346066048[30] = 0;
   out_6166512772346066048[31] = 0;
   out_6166512772346066048[32] = 0;
   out_6166512772346066048[33] = 0;
   out_6166512772346066048[34] = 0;
   out_6166512772346066048[35] = 0;
   out_6166512772346066048[36] = 0;
   out_6166512772346066048[37] = 0;
   out_6166512772346066048[38] = 0;
   out_6166512772346066048[39] = 0;
   out_6166512772346066048[40] = 0;
   out_6166512772346066048[41] = 0;
   out_6166512772346066048[42] = 0;
   out_6166512772346066048[43] = 0;
   out_6166512772346066048[44] = 1;
   out_6166512772346066048[45] = 0;
   out_6166512772346066048[46] = 0;
   out_6166512772346066048[47] = 0;
   out_6166512772346066048[48] = 0;
   out_6166512772346066048[49] = 0;
   out_6166512772346066048[50] = 0;
   out_6166512772346066048[51] = 0;
   out_6166512772346066048[52] = 0;
   out_6166512772346066048[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_123171153570584636) {
  err_fun(nom_x, delta_x, out_123171153570584636);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7108109453901944979) {
  inv_err_fun(nom_x, true_x, out_7108109453901944979);
}
void pose_H_mod_fun(double *state, double *out_5860637326007127590) {
  H_mod_fun(state, out_5860637326007127590);
}
void pose_f_fun(double *state, double dt, double *out_2642635763429880619) {
  f_fun(state,  dt, out_2642635763429880619);
}
void pose_F_fun(double *state, double dt, double *out_3216622342893282823) {
  F_fun(state,  dt, out_3216622342893282823);
}
void pose_h_4(double *state, double *unused, double *out_4623240170406520960) {
  h_4(state, unused, out_4623240170406520960);
}
void pose_H_4(double *state, double *unused, double *out_3083724340050693752) {
  H_4(state, unused, out_3083724340050693752);
}
void pose_h_10(double *state, double *unused, double *out_7228063894277699179) {
  h_10(state, unused, out_7228063894277699179);
}
void pose_H_10(double *state, double *unused, double *out_3730352189753349300) {
  H_10(state, unused, out_3730352189753349300);
}
void pose_h_13(double *state, double *unused, double *out_2009578574573568644) {
  h_13(state, unused, out_2009578574573568644);
}
void pose_H_13(double *state, double *unused, double *out_6917479803353217776) {
  H_13(state, unused, out_6917479803353217776);
}
void pose_h_14(double *state, double *unused, double *out_1894615156720948793) {
  h_14(state, unused, out_1894615156720948793);
}
void pose_H_14(double *state, double *unused, double *out_6166512772346066048) {
  H_14(state, unused, out_6166512772346066048);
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
