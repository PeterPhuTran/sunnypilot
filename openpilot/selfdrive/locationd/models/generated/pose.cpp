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
void err_fun(double *nom_x, double *delta_x, double *out_3031989377508498878) {
   out_3031989377508498878[0] = delta_x[0] + nom_x[0];
   out_3031989377508498878[1] = delta_x[1] + nom_x[1];
   out_3031989377508498878[2] = delta_x[2] + nom_x[2];
   out_3031989377508498878[3] = delta_x[3] + nom_x[3];
   out_3031989377508498878[4] = delta_x[4] + nom_x[4];
   out_3031989377508498878[5] = delta_x[5] + nom_x[5];
   out_3031989377508498878[6] = delta_x[6] + nom_x[6];
   out_3031989377508498878[7] = delta_x[7] + nom_x[7];
   out_3031989377508498878[8] = delta_x[8] + nom_x[8];
   out_3031989377508498878[9] = delta_x[9] + nom_x[9];
   out_3031989377508498878[10] = delta_x[10] + nom_x[10];
   out_3031989377508498878[11] = delta_x[11] + nom_x[11];
   out_3031989377508498878[12] = delta_x[12] + nom_x[12];
   out_3031989377508498878[13] = delta_x[13] + nom_x[13];
   out_3031989377508498878[14] = delta_x[14] + nom_x[14];
   out_3031989377508498878[15] = delta_x[15] + nom_x[15];
   out_3031989377508498878[16] = delta_x[16] + nom_x[16];
   out_3031989377508498878[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7962495483210673319) {
   out_7962495483210673319[0] = -nom_x[0] + true_x[0];
   out_7962495483210673319[1] = -nom_x[1] + true_x[1];
   out_7962495483210673319[2] = -nom_x[2] + true_x[2];
   out_7962495483210673319[3] = -nom_x[3] + true_x[3];
   out_7962495483210673319[4] = -nom_x[4] + true_x[4];
   out_7962495483210673319[5] = -nom_x[5] + true_x[5];
   out_7962495483210673319[6] = -nom_x[6] + true_x[6];
   out_7962495483210673319[7] = -nom_x[7] + true_x[7];
   out_7962495483210673319[8] = -nom_x[8] + true_x[8];
   out_7962495483210673319[9] = -nom_x[9] + true_x[9];
   out_7962495483210673319[10] = -nom_x[10] + true_x[10];
   out_7962495483210673319[11] = -nom_x[11] + true_x[11];
   out_7962495483210673319[12] = -nom_x[12] + true_x[12];
   out_7962495483210673319[13] = -nom_x[13] + true_x[13];
   out_7962495483210673319[14] = -nom_x[14] + true_x[14];
   out_7962495483210673319[15] = -nom_x[15] + true_x[15];
   out_7962495483210673319[16] = -nom_x[16] + true_x[16];
   out_7962495483210673319[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4406747967690405040) {
   out_4406747967690405040[0] = 1.0;
   out_4406747967690405040[1] = 0.0;
   out_4406747967690405040[2] = 0.0;
   out_4406747967690405040[3] = 0.0;
   out_4406747967690405040[4] = 0.0;
   out_4406747967690405040[5] = 0.0;
   out_4406747967690405040[6] = 0.0;
   out_4406747967690405040[7] = 0.0;
   out_4406747967690405040[8] = 0.0;
   out_4406747967690405040[9] = 0.0;
   out_4406747967690405040[10] = 0.0;
   out_4406747967690405040[11] = 0.0;
   out_4406747967690405040[12] = 0.0;
   out_4406747967690405040[13] = 0.0;
   out_4406747967690405040[14] = 0.0;
   out_4406747967690405040[15] = 0.0;
   out_4406747967690405040[16] = 0.0;
   out_4406747967690405040[17] = 0.0;
   out_4406747967690405040[18] = 0.0;
   out_4406747967690405040[19] = 1.0;
   out_4406747967690405040[20] = 0.0;
   out_4406747967690405040[21] = 0.0;
   out_4406747967690405040[22] = 0.0;
   out_4406747967690405040[23] = 0.0;
   out_4406747967690405040[24] = 0.0;
   out_4406747967690405040[25] = 0.0;
   out_4406747967690405040[26] = 0.0;
   out_4406747967690405040[27] = 0.0;
   out_4406747967690405040[28] = 0.0;
   out_4406747967690405040[29] = 0.0;
   out_4406747967690405040[30] = 0.0;
   out_4406747967690405040[31] = 0.0;
   out_4406747967690405040[32] = 0.0;
   out_4406747967690405040[33] = 0.0;
   out_4406747967690405040[34] = 0.0;
   out_4406747967690405040[35] = 0.0;
   out_4406747967690405040[36] = 0.0;
   out_4406747967690405040[37] = 0.0;
   out_4406747967690405040[38] = 1.0;
   out_4406747967690405040[39] = 0.0;
   out_4406747967690405040[40] = 0.0;
   out_4406747967690405040[41] = 0.0;
   out_4406747967690405040[42] = 0.0;
   out_4406747967690405040[43] = 0.0;
   out_4406747967690405040[44] = 0.0;
   out_4406747967690405040[45] = 0.0;
   out_4406747967690405040[46] = 0.0;
   out_4406747967690405040[47] = 0.0;
   out_4406747967690405040[48] = 0.0;
   out_4406747967690405040[49] = 0.0;
   out_4406747967690405040[50] = 0.0;
   out_4406747967690405040[51] = 0.0;
   out_4406747967690405040[52] = 0.0;
   out_4406747967690405040[53] = 0.0;
   out_4406747967690405040[54] = 0.0;
   out_4406747967690405040[55] = 0.0;
   out_4406747967690405040[56] = 0.0;
   out_4406747967690405040[57] = 1.0;
   out_4406747967690405040[58] = 0.0;
   out_4406747967690405040[59] = 0.0;
   out_4406747967690405040[60] = 0.0;
   out_4406747967690405040[61] = 0.0;
   out_4406747967690405040[62] = 0.0;
   out_4406747967690405040[63] = 0.0;
   out_4406747967690405040[64] = 0.0;
   out_4406747967690405040[65] = 0.0;
   out_4406747967690405040[66] = 0.0;
   out_4406747967690405040[67] = 0.0;
   out_4406747967690405040[68] = 0.0;
   out_4406747967690405040[69] = 0.0;
   out_4406747967690405040[70] = 0.0;
   out_4406747967690405040[71] = 0.0;
   out_4406747967690405040[72] = 0.0;
   out_4406747967690405040[73] = 0.0;
   out_4406747967690405040[74] = 0.0;
   out_4406747967690405040[75] = 0.0;
   out_4406747967690405040[76] = 1.0;
   out_4406747967690405040[77] = 0.0;
   out_4406747967690405040[78] = 0.0;
   out_4406747967690405040[79] = 0.0;
   out_4406747967690405040[80] = 0.0;
   out_4406747967690405040[81] = 0.0;
   out_4406747967690405040[82] = 0.0;
   out_4406747967690405040[83] = 0.0;
   out_4406747967690405040[84] = 0.0;
   out_4406747967690405040[85] = 0.0;
   out_4406747967690405040[86] = 0.0;
   out_4406747967690405040[87] = 0.0;
   out_4406747967690405040[88] = 0.0;
   out_4406747967690405040[89] = 0.0;
   out_4406747967690405040[90] = 0.0;
   out_4406747967690405040[91] = 0.0;
   out_4406747967690405040[92] = 0.0;
   out_4406747967690405040[93] = 0.0;
   out_4406747967690405040[94] = 0.0;
   out_4406747967690405040[95] = 1.0;
   out_4406747967690405040[96] = 0.0;
   out_4406747967690405040[97] = 0.0;
   out_4406747967690405040[98] = 0.0;
   out_4406747967690405040[99] = 0.0;
   out_4406747967690405040[100] = 0.0;
   out_4406747967690405040[101] = 0.0;
   out_4406747967690405040[102] = 0.0;
   out_4406747967690405040[103] = 0.0;
   out_4406747967690405040[104] = 0.0;
   out_4406747967690405040[105] = 0.0;
   out_4406747967690405040[106] = 0.0;
   out_4406747967690405040[107] = 0.0;
   out_4406747967690405040[108] = 0.0;
   out_4406747967690405040[109] = 0.0;
   out_4406747967690405040[110] = 0.0;
   out_4406747967690405040[111] = 0.0;
   out_4406747967690405040[112] = 0.0;
   out_4406747967690405040[113] = 0.0;
   out_4406747967690405040[114] = 1.0;
   out_4406747967690405040[115] = 0.0;
   out_4406747967690405040[116] = 0.0;
   out_4406747967690405040[117] = 0.0;
   out_4406747967690405040[118] = 0.0;
   out_4406747967690405040[119] = 0.0;
   out_4406747967690405040[120] = 0.0;
   out_4406747967690405040[121] = 0.0;
   out_4406747967690405040[122] = 0.0;
   out_4406747967690405040[123] = 0.0;
   out_4406747967690405040[124] = 0.0;
   out_4406747967690405040[125] = 0.0;
   out_4406747967690405040[126] = 0.0;
   out_4406747967690405040[127] = 0.0;
   out_4406747967690405040[128] = 0.0;
   out_4406747967690405040[129] = 0.0;
   out_4406747967690405040[130] = 0.0;
   out_4406747967690405040[131] = 0.0;
   out_4406747967690405040[132] = 0.0;
   out_4406747967690405040[133] = 1.0;
   out_4406747967690405040[134] = 0.0;
   out_4406747967690405040[135] = 0.0;
   out_4406747967690405040[136] = 0.0;
   out_4406747967690405040[137] = 0.0;
   out_4406747967690405040[138] = 0.0;
   out_4406747967690405040[139] = 0.0;
   out_4406747967690405040[140] = 0.0;
   out_4406747967690405040[141] = 0.0;
   out_4406747967690405040[142] = 0.0;
   out_4406747967690405040[143] = 0.0;
   out_4406747967690405040[144] = 0.0;
   out_4406747967690405040[145] = 0.0;
   out_4406747967690405040[146] = 0.0;
   out_4406747967690405040[147] = 0.0;
   out_4406747967690405040[148] = 0.0;
   out_4406747967690405040[149] = 0.0;
   out_4406747967690405040[150] = 0.0;
   out_4406747967690405040[151] = 0.0;
   out_4406747967690405040[152] = 1.0;
   out_4406747967690405040[153] = 0.0;
   out_4406747967690405040[154] = 0.0;
   out_4406747967690405040[155] = 0.0;
   out_4406747967690405040[156] = 0.0;
   out_4406747967690405040[157] = 0.0;
   out_4406747967690405040[158] = 0.0;
   out_4406747967690405040[159] = 0.0;
   out_4406747967690405040[160] = 0.0;
   out_4406747967690405040[161] = 0.0;
   out_4406747967690405040[162] = 0.0;
   out_4406747967690405040[163] = 0.0;
   out_4406747967690405040[164] = 0.0;
   out_4406747967690405040[165] = 0.0;
   out_4406747967690405040[166] = 0.0;
   out_4406747967690405040[167] = 0.0;
   out_4406747967690405040[168] = 0.0;
   out_4406747967690405040[169] = 0.0;
   out_4406747967690405040[170] = 0.0;
   out_4406747967690405040[171] = 1.0;
   out_4406747967690405040[172] = 0.0;
   out_4406747967690405040[173] = 0.0;
   out_4406747967690405040[174] = 0.0;
   out_4406747967690405040[175] = 0.0;
   out_4406747967690405040[176] = 0.0;
   out_4406747967690405040[177] = 0.0;
   out_4406747967690405040[178] = 0.0;
   out_4406747967690405040[179] = 0.0;
   out_4406747967690405040[180] = 0.0;
   out_4406747967690405040[181] = 0.0;
   out_4406747967690405040[182] = 0.0;
   out_4406747967690405040[183] = 0.0;
   out_4406747967690405040[184] = 0.0;
   out_4406747967690405040[185] = 0.0;
   out_4406747967690405040[186] = 0.0;
   out_4406747967690405040[187] = 0.0;
   out_4406747967690405040[188] = 0.0;
   out_4406747967690405040[189] = 0.0;
   out_4406747967690405040[190] = 1.0;
   out_4406747967690405040[191] = 0.0;
   out_4406747967690405040[192] = 0.0;
   out_4406747967690405040[193] = 0.0;
   out_4406747967690405040[194] = 0.0;
   out_4406747967690405040[195] = 0.0;
   out_4406747967690405040[196] = 0.0;
   out_4406747967690405040[197] = 0.0;
   out_4406747967690405040[198] = 0.0;
   out_4406747967690405040[199] = 0.0;
   out_4406747967690405040[200] = 0.0;
   out_4406747967690405040[201] = 0.0;
   out_4406747967690405040[202] = 0.0;
   out_4406747967690405040[203] = 0.0;
   out_4406747967690405040[204] = 0.0;
   out_4406747967690405040[205] = 0.0;
   out_4406747967690405040[206] = 0.0;
   out_4406747967690405040[207] = 0.0;
   out_4406747967690405040[208] = 0.0;
   out_4406747967690405040[209] = 1.0;
   out_4406747967690405040[210] = 0.0;
   out_4406747967690405040[211] = 0.0;
   out_4406747967690405040[212] = 0.0;
   out_4406747967690405040[213] = 0.0;
   out_4406747967690405040[214] = 0.0;
   out_4406747967690405040[215] = 0.0;
   out_4406747967690405040[216] = 0.0;
   out_4406747967690405040[217] = 0.0;
   out_4406747967690405040[218] = 0.0;
   out_4406747967690405040[219] = 0.0;
   out_4406747967690405040[220] = 0.0;
   out_4406747967690405040[221] = 0.0;
   out_4406747967690405040[222] = 0.0;
   out_4406747967690405040[223] = 0.0;
   out_4406747967690405040[224] = 0.0;
   out_4406747967690405040[225] = 0.0;
   out_4406747967690405040[226] = 0.0;
   out_4406747967690405040[227] = 0.0;
   out_4406747967690405040[228] = 1.0;
   out_4406747967690405040[229] = 0.0;
   out_4406747967690405040[230] = 0.0;
   out_4406747967690405040[231] = 0.0;
   out_4406747967690405040[232] = 0.0;
   out_4406747967690405040[233] = 0.0;
   out_4406747967690405040[234] = 0.0;
   out_4406747967690405040[235] = 0.0;
   out_4406747967690405040[236] = 0.0;
   out_4406747967690405040[237] = 0.0;
   out_4406747967690405040[238] = 0.0;
   out_4406747967690405040[239] = 0.0;
   out_4406747967690405040[240] = 0.0;
   out_4406747967690405040[241] = 0.0;
   out_4406747967690405040[242] = 0.0;
   out_4406747967690405040[243] = 0.0;
   out_4406747967690405040[244] = 0.0;
   out_4406747967690405040[245] = 0.0;
   out_4406747967690405040[246] = 0.0;
   out_4406747967690405040[247] = 1.0;
   out_4406747967690405040[248] = 0.0;
   out_4406747967690405040[249] = 0.0;
   out_4406747967690405040[250] = 0.0;
   out_4406747967690405040[251] = 0.0;
   out_4406747967690405040[252] = 0.0;
   out_4406747967690405040[253] = 0.0;
   out_4406747967690405040[254] = 0.0;
   out_4406747967690405040[255] = 0.0;
   out_4406747967690405040[256] = 0.0;
   out_4406747967690405040[257] = 0.0;
   out_4406747967690405040[258] = 0.0;
   out_4406747967690405040[259] = 0.0;
   out_4406747967690405040[260] = 0.0;
   out_4406747967690405040[261] = 0.0;
   out_4406747967690405040[262] = 0.0;
   out_4406747967690405040[263] = 0.0;
   out_4406747967690405040[264] = 0.0;
   out_4406747967690405040[265] = 0.0;
   out_4406747967690405040[266] = 1.0;
   out_4406747967690405040[267] = 0.0;
   out_4406747967690405040[268] = 0.0;
   out_4406747967690405040[269] = 0.0;
   out_4406747967690405040[270] = 0.0;
   out_4406747967690405040[271] = 0.0;
   out_4406747967690405040[272] = 0.0;
   out_4406747967690405040[273] = 0.0;
   out_4406747967690405040[274] = 0.0;
   out_4406747967690405040[275] = 0.0;
   out_4406747967690405040[276] = 0.0;
   out_4406747967690405040[277] = 0.0;
   out_4406747967690405040[278] = 0.0;
   out_4406747967690405040[279] = 0.0;
   out_4406747967690405040[280] = 0.0;
   out_4406747967690405040[281] = 0.0;
   out_4406747967690405040[282] = 0.0;
   out_4406747967690405040[283] = 0.0;
   out_4406747967690405040[284] = 0.0;
   out_4406747967690405040[285] = 1.0;
   out_4406747967690405040[286] = 0.0;
   out_4406747967690405040[287] = 0.0;
   out_4406747967690405040[288] = 0.0;
   out_4406747967690405040[289] = 0.0;
   out_4406747967690405040[290] = 0.0;
   out_4406747967690405040[291] = 0.0;
   out_4406747967690405040[292] = 0.0;
   out_4406747967690405040[293] = 0.0;
   out_4406747967690405040[294] = 0.0;
   out_4406747967690405040[295] = 0.0;
   out_4406747967690405040[296] = 0.0;
   out_4406747967690405040[297] = 0.0;
   out_4406747967690405040[298] = 0.0;
   out_4406747967690405040[299] = 0.0;
   out_4406747967690405040[300] = 0.0;
   out_4406747967690405040[301] = 0.0;
   out_4406747967690405040[302] = 0.0;
   out_4406747967690405040[303] = 0.0;
   out_4406747967690405040[304] = 1.0;
   out_4406747967690405040[305] = 0.0;
   out_4406747967690405040[306] = 0.0;
   out_4406747967690405040[307] = 0.0;
   out_4406747967690405040[308] = 0.0;
   out_4406747967690405040[309] = 0.0;
   out_4406747967690405040[310] = 0.0;
   out_4406747967690405040[311] = 0.0;
   out_4406747967690405040[312] = 0.0;
   out_4406747967690405040[313] = 0.0;
   out_4406747967690405040[314] = 0.0;
   out_4406747967690405040[315] = 0.0;
   out_4406747967690405040[316] = 0.0;
   out_4406747967690405040[317] = 0.0;
   out_4406747967690405040[318] = 0.0;
   out_4406747967690405040[319] = 0.0;
   out_4406747967690405040[320] = 0.0;
   out_4406747967690405040[321] = 0.0;
   out_4406747967690405040[322] = 0.0;
   out_4406747967690405040[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6968510311653016679) {
   out_6968510311653016679[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6968510311653016679[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6968510311653016679[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6968510311653016679[3] = dt*state[12] + state[3];
   out_6968510311653016679[4] = dt*state[13] + state[4];
   out_6968510311653016679[5] = dt*state[14] + state[5];
   out_6968510311653016679[6] = state[6];
   out_6968510311653016679[7] = state[7];
   out_6968510311653016679[8] = state[8];
   out_6968510311653016679[9] = state[9];
   out_6968510311653016679[10] = state[10];
   out_6968510311653016679[11] = state[11];
   out_6968510311653016679[12] = state[12];
   out_6968510311653016679[13] = state[13];
   out_6968510311653016679[14] = state[14];
   out_6968510311653016679[15] = state[15];
   out_6968510311653016679[16] = state[16];
   out_6968510311653016679[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4968396909754683074) {
   out_4968396909754683074[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4968396909754683074[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4968396909754683074[2] = 0;
   out_4968396909754683074[3] = 0;
   out_4968396909754683074[4] = 0;
   out_4968396909754683074[5] = 0;
   out_4968396909754683074[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4968396909754683074[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4968396909754683074[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4968396909754683074[9] = 0;
   out_4968396909754683074[10] = 0;
   out_4968396909754683074[11] = 0;
   out_4968396909754683074[12] = 0;
   out_4968396909754683074[13] = 0;
   out_4968396909754683074[14] = 0;
   out_4968396909754683074[15] = 0;
   out_4968396909754683074[16] = 0;
   out_4968396909754683074[17] = 0;
   out_4968396909754683074[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4968396909754683074[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4968396909754683074[20] = 0;
   out_4968396909754683074[21] = 0;
   out_4968396909754683074[22] = 0;
   out_4968396909754683074[23] = 0;
   out_4968396909754683074[24] = 0;
   out_4968396909754683074[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4968396909754683074[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4968396909754683074[27] = 0;
   out_4968396909754683074[28] = 0;
   out_4968396909754683074[29] = 0;
   out_4968396909754683074[30] = 0;
   out_4968396909754683074[31] = 0;
   out_4968396909754683074[32] = 0;
   out_4968396909754683074[33] = 0;
   out_4968396909754683074[34] = 0;
   out_4968396909754683074[35] = 0;
   out_4968396909754683074[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4968396909754683074[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4968396909754683074[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4968396909754683074[39] = 0;
   out_4968396909754683074[40] = 0;
   out_4968396909754683074[41] = 0;
   out_4968396909754683074[42] = 0;
   out_4968396909754683074[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4968396909754683074[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4968396909754683074[45] = 0;
   out_4968396909754683074[46] = 0;
   out_4968396909754683074[47] = 0;
   out_4968396909754683074[48] = 0;
   out_4968396909754683074[49] = 0;
   out_4968396909754683074[50] = 0;
   out_4968396909754683074[51] = 0;
   out_4968396909754683074[52] = 0;
   out_4968396909754683074[53] = 0;
   out_4968396909754683074[54] = 0;
   out_4968396909754683074[55] = 0;
   out_4968396909754683074[56] = 0;
   out_4968396909754683074[57] = 1;
   out_4968396909754683074[58] = 0;
   out_4968396909754683074[59] = 0;
   out_4968396909754683074[60] = 0;
   out_4968396909754683074[61] = 0;
   out_4968396909754683074[62] = 0;
   out_4968396909754683074[63] = 0;
   out_4968396909754683074[64] = 0;
   out_4968396909754683074[65] = 0;
   out_4968396909754683074[66] = dt;
   out_4968396909754683074[67] = 0;
   out_4968396909754683074[68] = 0;
   out_4968396909754683074[69] = 0;
   out_4968396909754683074[70] = 0;
   out_4968396909754683074[71] = 0;
   out_4968396909754683074[72] = 0;
   out_4968396909754683074[73] = 0;
   out_4968396909754683074[74] = 0;
   out_4968396909754683074[75] = 0;
   out_4968396909754683074[76] = 1;
   out_4968396909754683074[77] = 0;
   out_4968396909754683074[78] = 0;
   out_4968396909754683074[79] = 0;
   out_4968396909754683074[80] = 0;
   out_4968396909754683074[81] = 0;
   out_4968396909754683074[82] = 0;
   out_4968396909754683074[83] = 0;
   out_4968396909754683074[84] = 0;
   out_4968396909754683074[85] = dt;
   out_4968396909754683074[86] = 0;
   out_4968396909754683074[87] = 0;
   out_4968396909754683074[88] = 0;
   out_4968396909754683074[89] = 0;
   out_4968396909754683074[90] = 0;
   out_4968396909754683074[91] = 0;
   out_4968396909754683074[92] = 0;
   out_4968396909754683074[93] = 0;
   out_4968396909754683074[94] = 0;
   out_4968396909754683074[95] = 1;
   out_4968396909754683074[96] = 0;
   out_4968396909754683074[97] = 0;
   out_4968396909754683074[98] = 0;
   out_4968396909754683074[99] = 0;
   out_4968396909754683074[100] = 0;
   out_4968396909754683074[101] = 0;
   out_4968396909754683074[102] = 0;
   out_4968396909754683074[103] = 0;
   out_4968396909754683074[104] = dt;
   out_4968396909754683074[105] = 0;
   out_4968396909754683074[106] = 0;
   out_4968396909754683074[107] = 0;
   out_4968396909754683074[108] = 0;
   out_4968396909754683074[109] = 0;
   out_4968396909754683074[110] = 0;
   out_4968396909754683074[111] = 0;
   out_4968396909754683074[112] = 0;
   out_4968396909754683074[113] = 0;
   out_4968396909754683074[114] = 1;
   out_4968396909754683074[115] = 0;
   out_4968396909754683074[116] = 0;
   out_4968396909754683074[117] = 0;
   out_4968396909754683074[118] = 0;
   out_4968396909754683074[119] = 0;
   out_4968396909754683074[120] = 0;
   out_4968396909754683074[121] = 0;
   out_4968396909754683074[122] = 0;
   out_4968396909754683074[123] = 0;
   out_4968396909754683074[124] = 0;
   out_4968396909754683074[125] = 0;
   out_4968396909754683074[126] = 0;
   out_4968396909754683074[127] = 0;
   out_4968396909754683074[128] = 0;
   out_4968396909754683074[129] = 0;
   out_4968396909754683074[130] = 0;
   out_4968396909754683074[131] = 0;
   out_4968396909754683074[132] = 0;
   out_4968396909754683074[133] = 1;
   out_4968396909754683074[134] = 0;
   out_4968396909754683074[135] = 0;
   out_4968396909754683074[136] = 0;
   out_4968396909754683074[137] = 0;
   out_4968396909754683074[138] = 0;
   out_4968396909754683074[139] = 0;
   out_4968396909754683074[140] = 0;
   out_4968396909754683074[141] = 0;
   out_4968396909754683074[142] = 0;
   out_4968396909754683074[143] = 0;
   out_4968396909754683074[144] = 0;
   out_4968396909754683074[145] = 0;
   out_4968396909754683074[146] = 0;
   out_4968396909754683074[147] = 0;
   out_4968396909754683074[148] = 0;
   out_4968396909754683074[149] = 0;
   out_4968396909754683074[150] = 0;
   out_4968396909754683074[151] = 0;
   out_4968396909754683074[152] = 1;
   out_4968396909754683074[153] = 0;
   out_4968396909754683074[154] = 0;
   out_4968396909754683074[155] = 0;
   out_4968396909754683074[156] = 0;
   out_4968396909754683074[157] = 0;
   out_4968396909754683074[158] = 0;
   out_4968396909754683074[159] = 0;
   out_4968396909754683074[160] = 0;
   out_4968396909754683074[161] = 0;
   out_4968396909754683074[162] = 0;
   out_4968396909754683074[163] = 0;
   out_4968396909754683074[164] = 0;
   out_4968396909754683074[165] = 0;
   out_4968396909754683074[166] = 0;
   out_4968396909754683074[167] = 0;
   out_4968396909754683074[168] = 0;
   out_4968396909754683074[169] = 0;
   out_4968396909754683074[170] = 0;
   out_4968396909754683074[171] = 1;
   out_4968396909754683074[172] = 0;
   out_4968396909754683074[173] = 0;
   out_4968396909754683074[174] = 0;
   out_4968396909754683074[175] = 0;
   out_4968396909754683074[176] = 0;
   out_4968396909754683074[177] = 0;
   out_4968396909754683074[178] = 0;
   out_4968396909754683074[179] = 0;
   out_4968396909754683074[180] = 0;
   out_4968396909754683074[181] = 0;
   out_4968396909754683074[182] = 0;
   out_4968396909754683074[183] = 0;
   out_4968396909754683074[184] = 0;
   out_4968396909754683074[185] = 0;
   out_4968396909754683074[186] = 0;
   out_4968396909754683074[187] = 0;
   out_4968396909754683074[188] = 0;
   out_4968396909754683074[189] = 0;
   out_4968396909754683074[190] = 1;
   out_4968396909754683074[191] = 0;
   out_4968396909754683074[192] = 0;
   out_4968396909754683074[193] = 0;
   out_4968396909754683074[194] = 0;
   out_4968396909754683074[195] = 0;
   out_4968396909754683074[196] = 0;
   out_4968396909754683074[197] = 0;
   out_4968396909754683074[198] = 0;
   out_4968396909754683074[199] = 0;
   out_4968396909754683074[200] = 0;
   out_4968396909754683074[201] = 0;
   out_4968396909754683074[202] = 0;
   out_4968396909754683074[203] = 0;
   out_4968396909754683074[204] = 0;
   out_4968396909754683074[205] = 0;
   out_4968396909754683074[206] = 0;
   out_4968396909754683074[207] = 0;
   out_4968396909754683074[208] = 0;
   out_4968396909754683074[209] = 1;
   out_4968396909754683074[210] = 0;
   out_4968396909754683074[211] = 0;
   out_4968396909754683074[212] = 0;
   out_4968396909754683074[213] = 0;
   out_4968396909754683074[214] = 0;
   out_4968396909754683074[215] = 0;
   out_4968396909754683074[216] = 0;
   out_4968396909754683074[217] = 0;
   out_4968396909754683074[218] = 0;
   out_4968396909754683074[219] = 0;
   out_4968396909754683074[220] = 0;
   out_4968396909754683074[221] = 0;
   out_4968396909754683074[222] = 0;
   out_4968396909754683074[223] = 0;
   out_4968396909754683074[224] = 0;
   out_4968396909754683074[225] = 0;
   out_4968396909754683074[226] = 0;
   out_4968396909754683074[227] = 0;
   out_4968396909754683074[228] = 1;
   out_4968396909754683074[229] = 0;
   out_4968396909754683074[230] = 0;
   out_4968396909754683074[231] = 0;
   out_4968396909754683074[232] = 0;
   out_4968396909754683074[233] = 0;
   out_4968396909754683074[234] = 0;
   out_4968396909754683074[235] = 0;
   out_4968396909754683074[236] = 0;
   out_4968396909754683074[237] = 0;
   out_4968396909754683074[238] = 0;
   out_4968396909754683074[239] = 0;
   out_4968396909754683074[240] = 0;
   out_4968396909754683074[241] = 0;
   out_4968396909754683074[242] = 0;
   out_4968396909754683074[243] = 0;
   out_4968396909754683074[244] = 0;
   out_4968396909754683074[245] = 0;
   out_4968396909754683074[246] = 0;
   out_4968396909754683074[247] = 1;
   out_4968396909754683074[248] = 0;
   out_4968396909754683074[249] = 0;
   out_4968396909754683074[250] = 0;
   out_4968396909754683074[251] = 0;
   out_4968396909754683074[252] = 0;
   out_4968396909754683074[253] = 0;
   out_4968396909754683074[254] = 0;
   out_4968396909754683074[255] = 0;
   out_4968396909754683074[256] = 0;
   out_4968396909754683074[257] = 0;
   out_4968396909754683074[258] = 0;
   out_4968396909754683074[259] = 0;
   out_4968396909754683074[260] = 0;
   out_4968396909754683074[261] = 0;
   out_4968396909754683074[262] = 0;
   out_4968396909754683074[263] = 0;
   out_4968396909754683074[264] = 0;
   out_4968396909754683074[265] = 0;
   out_4968396909754683074[266] = 1;
   out_4968396909754683074[267] = 0;
   out_4968396909754683074[268] = 0;
   out_4968396909754683074[269] = 0;
   out_4968396909754683074[270] = 0;
   out_4968396909754683074[271] = 0;
   out_4968396909754683074[272] = 0;
   out_4968396909754683074[273] = 0;
   out_4968396909754683074[274] = 0;
   out_4968396909754683074[275] = 0;
   out_4968396909754683074[276] = 0;
   out_4968396909754683074[277] = 0;
   out_4968396909754683074[278] = 0;
   out_4968396909754683074[279] = 0;
   out_4968396909754683074[280] = 0;
   out_4968396909754683074[281] = 0;
   out_4968396909754683074[282] = 0;
   out_4968396909754683074[283] = 0;
   out_4968396909754683074[284] = 0;
   out_4968396909754683074[285] = 1;
   out_4968396909754683074[286] = 0;
   out_4968396909754683074[287] = 0;
   out_4968396909754683074[288] = 0;
   out_4968396909754683074[289] = 0;
   out_4968396909754683074[290] = 0;
   out_4968396909754683074[291] = 0;
   out_4968396909754683074[292] = 0;
   out_4968396909754683074[293] = 0;
   out_4968396909754683074[294] = 0;
   out_4968396909754683074[295] = 0;
   out_4968396909754683074[296] = 0;
   out_4968396909754683074[297] = 0;
   out_4968396909754683074[298] = 0;
   out_4968396909754683074[299] = 0;
   out_4968396909754683074[300] = 0;
   out_4968396909754683074[301] = 0;
   out_4968396909754683074[302] = 0;
   out_4968396909754683074[303] = 0;
   out_4968396909754683074[304] = 1;
   out_4968396909754683074[305] = 0;
   out_4968396909754683074[306] = 0;
   out_4968396909754683074[307] = 0;
   out_4968396909754683074[308] = 0;
   out_4968396909754683074[309] = 0;
   out_4968396909754683074[310] = 0;
   out_4968396909754683074[311] = 0;
   out_4968396909754683074[312] = 0;
   out_4968396909754683074[313] = 0;
   out_4968396909754683074[314] = 0;
   out_4968396909754683074[315] = 0;
   out_4968396909754683074[316] = 0;
   out_4968396909754683074[317] = 0;
   out_4968396909754683074[318] = 0;
   out_4968396909754683074[319] = 0;
   out_4968396909754683074[320] = 0;
   out_4968396909754683074[321] = 0;
   out_4968396909754683074[322] = 0;
   out_4968396909754683074[323] = 1;
}
void h_4(double *state, double *unused, double *out_3473330481767618507) {
   out_3473330481767618507[0] = state[6] + state[9];
   out_3473330481767618507[1] = state[7] + state[10];
   out_3473330481767618507[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8887477720980065841) {
   out_8887477720980065841[0] = 0;
   out_8887477720980065841[1] = 0;
   out_8887477720980065841[2] = 0;
   out_8887477720980065841[3] = 0;
   out_8887477720980065841[4] = 0;
   out_8887477720980065841[5] = 0;
   out_8887477720980065841[6] = 1;
   out_8887477720980065841[7] = 0;
   out_8887477720980065841[8] = 0;
   out_8887477720980065841[9] = 1;
   out_8887477720980065841[10] = 0;
   out_8887477720980065841[11] = 0;
   out_8887477720980065841[12] = 0;
   out_8887477720980065841[13] = 0;
   out_8887477720980065841[14] = 0;
   out_8887477720980065841[15] = 0;
   out_8887477720980065841[16] = 0;
   out_8887477720980065841[17] = 0;
   out_8887477720980065841[18] = 0;
   out_8887477720980065841[19] = 0;
   out_8887477720980065841[20] = 0;
   out_8887477720980065841[21] = 0;
   out_8887477720980065841[22] = 0;
   out_8887477720980065841[23] = 0;
   out_8887477720980065841[24] = 0;
   out_8887477720980065841[25] = 1;
   out_8887477720980065841[26] = 0;
   out_8887477720980065841[27] = 0;
   out_8887477720980065841[28] = 1;
   out_8887477720980065841[29] = 0;
   out_8887477720980065841[30] = 0;
   out_8887477720980065841[31] = 0;
   out_8887477720980065841[32] = 0;
   out_8887477720980065841[33] = 0;
   out_8887477720980065841[34] = 0;
   out_8887477720980065841[35] = 0;
   out_8887477720980065841[36] = 0;
   out_8887477720980065841[37] = 0;
   out_8887477720980065841[38] = 0;
   out_8887477720980065841[39] = 0;
   out_8887477720980065841[40] = 0;
   out_8887477720980065841[41] = 0;
   out_8887477720980065841[42] = 0;
   out_8887477720980065841[43] = 0;
   out_8887477720980065841[44] = 1;
   out_8887477720980065841[45] = 0;
   out_8887477720980065841[46] = 0;
   out_8887477720980065841[47] = 1;
   out_8887477720980065841[48] = 0;
   out_8887477720980065841[49] = 0;
   out_8887477720980065841[50] = 0;
   out_8887477720980065841[51] = 0;
   out_8887477720980065841[52] = 0;
   out_8887477720980065841[53] = 0;
}
void h_10(double *state, double *unused, double *out_5840392467616351208) {
   out_5840392467616351208[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5840392467616351208[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5840392467616351208[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_721610956022495061) {
   out_721610956022495061[0] = 0;
   out_721610956022495061[1] = 9.8100000000000005*cos(state[1]);
   out_721610956022495061[2] = 0;
   out_721610956022495061[3] = 0;
   out_721610956022495061[4] = -state[8];
   out_721610956022495061[5] = state[7];
   out_721610956022495061[6] = 0;
   out_721610956022495061[7] = state[5];
   out_721610956022495061[8] = -state[4];
   out_721610956022495061[9] = 0;
   out_721610956022495061[10] = 0;
   out_721610956022495061[11] = 0;
   out_721610956022495061[12] = 1;
   out_721610956022495061[13] = 0;
   out_721610956022495061[14] = 0;
   out_721610956022495061[15] = 1;
   out_721610956022495061[16] = 0;
   out_721610956022495061[17] = 0;
   out_721610956022495061[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_721610956022495061[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_721610956022495061[20] = 0;
   out_721610956022495061[21] = state[8];
   out_721610956022495061[22] = 0;
   out_721610956022495061[23] = -state[6];
   out_721610956022495061[24] = -state[5];
   out_721610956022495061[25] = 0;
   out_721610956022495061[26] = state[3];
   out_721610956022495061[27] = 0;
   out_721610956022495061[28] = 0;
   out_721610956022495061[29] = 0;
   out_721610956022495061[30] = 0;
   out_721610956022495061[31] = 1;
   out_721610956022495061[32] = 0;
   out_721610956022495061[33] = 0;
   out_721610956022495061[34] = 1;
   out_721610956022495061[35] = 0;
   out_721610956022495061[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_721610956022495061[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_721610956022495061[38] = 0;
   out_721610956022495061[39] = -state[7];
   out_721610956022495061[40] = state[6];
   out_721610956022495061[41] = 0;
   out_721610956022495061[42] = state[4];
   out_721610956022495061[43] = -state[3];
   out_721610956022495061[44] = 0;
   out_721610956022495061[45] = 0;
   out_721610956022495061[46] = 0;
   out_721610956022495061[47] = 0;
   out_721610956022495061[48] = 0;
   out_721610956022495061[49] = 0;
   out_721610956022495061[50] = 1;
   out_721610956022495061[51] = 0;
   out_721610956022495061[52] = 0;
   out_721610956022495061[53] = 1;
}
void h_13(double *state, double *unused, double *out_3355286486449602775) {
   out_3355286486449602775[0] = state[3];
   out_3355286486449602775[1] = state[4];
   out_3355286486449602775[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5675203895647733040) {
   out_5675203895647733040[0] = 0;
   out_5675203895647733040[1] = 0;
   out_5675203895647733040[2] = 0;
   out_5675203895647733040[3] = 1;
   out_5675203895647733040[4] = 0;
   out_5675203895647733040[5] = 0;
   out_5675203895647733040[6] = 0;
   out_5675203895647733040[7] = 0;
   out_5675203895647733040[8] = 0;
   out_5675203895647733040[9] = 0;
   out_5675203895647733040[10] = 0;
   out_5675203895647733040[11] = 0;
   out_5675203895647733040[12] = 0;
   out_5675203895647733040[13] = 0;
   out_5675203895647733040[14] = 0;
   out_5675203895647733040[15] = 0;
   out_5675203895647733040[16] = 0;
   out_5675203895647733040[17] = 0;
   out_5675203895647733040[18] = 0;
   out_5675203895647733040[19] = 0;
   out_5675203895647733040[20] = 0;
   out_5675203895647733040[21] = 0;
   out_5675203895647733040[22] = 1;
   out_5675203895647733040[23] = 0;
   out_5675203895647733040[24] = 0;
   out_5675203895647733040[25] = 0;
   out_5675203895647733040[26] = 0;
   out_5675203895647733040[27] = 0;
   out_5675203895647733040[28] = 0;
   out_5675203895647733040[29] = 0;
   out_5675203895647733040[30] = 0;
   out_5675203895647733040[31] = 0;
   out_5675203895647733040[32] = 0;
   out_5675203895647733040[33] = 0;
   out_5675203895647733040[34] = 0;
   out_5675203895647733040[35] = 0;
   out_5675203895647733040[36] = 0;
   out_5675203895647733040[37] = 0;
   out_5675203895647733040[38] = 0;
   out_5675203895647733040[39] = 0;
   out_5675203895647733040[40] = 0;
   out_5675203895647733040[41] = 1;
   out_5675203895647733040[42] = 0;
   out_5675203895647733040[43] = 0;
   out_5675203895647733040[44] = 0;
   out_5675203895647733040[45] = 0;
   out_5675203895647733040[46] = 0;
   out_5675203895647733040[47] = 0;
   out_5675203895647733040[48] = 0;
   out_5675203895647733040[49] = 0;
   out_5675203895647733040[50] = 0;
   out_5675203895647733040[51] = 0;
   out_5675203895647733040[52] = 0;
   out_5675203895647733040[53] = 0;
}
void h_14(double *state, double *unused, double *out_8869001503921146619) {
   out_8869001503921146619[0] = state[6];
   out_8869001503921146619[1] = state[7];
   out_8869001503921146619[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6476477920434113479) {
   out_6476477920434113479[0] = 0;
   out_6476477920434113479[1] = 0;
   out_6476477920434113479[2] = 0;
   out_6476477920434113479[3] = 0;
   out_6476477920434113479[4] = 0;
   out_6476477920434113479[5] = 0;
   out_6476477920434113479[6] = 1;
   out_6476477920434113479[7] = 0;
   out_6476477920434113479[8] = 0;
   out_6476477920434113479[9] = 0;
   out_6476477920434113479[10] = 0;
   out_6476477920434113479[11] = 0;
   out_6476477920434113479[12] = 0;
   out_6476477920434113479[13] = 0;
   out_6476477920434113479[14] = 0;
   out_6476477920434113479[15] = 0;
   out_6476477920434113479[16] = 0;
   out_6476477920434113479[17] = 0;
   out_6476477920434113479[18] = 0;
   out_6476477920434113479[19] = 0;
   out_6476477920434113479[20] = 0;
   out_6476477920434113479[21] = 0;
   out_6476477920434113479[22] = 0;
   out_6476477920434113479[23] = 0;
   out_6476477920434113479[24] = 0;
   out_6476477920434113479[25] = 1;
   out_6476477920434113479[26] = 0;
   out_6476477920434113479[27] = 0;
   out_6476477920434113479[28] = 0;
   out_6476477920434113479[29] = 0;
   out_6476477920434113479[30] = 0;
   out_6476477920434113479[31] = 0;
   out_6476477920434113479[32] = 0;
   out_6476477920434113479[33] = 0;
   out_6476477920434113479[34] = 0;
   out_6476477920434113479[35] = 0;
   out_6476477920434113479[36] = 0;
   out_6476477920434113479[37] = 0;
   out_6476477920434113479[38] = 0;
   out_6476477920434113479[39] = 0;
   out_6476477920434113479[40] = 0;
   out_6476477920434113479[41] = 0;
   out_6476477920434113479[42] = 0;
   out_6476477920434113479[43] = 0;
   out_6476477920434113479[44] = 1;
   out_6476477920434113479[45] = 0;
   out_6476477920434113479[46] = 0;
   out_6476477920434113479[47] = 0;
   out_6476477920434113479[48] = 0;
   out_6476477920434113479[49] = 0;
   out_6476477920434113479[50] = 0;
   out_6476477920434113479[51] = 0;
   out_6476477920434113479[52] = 0;
   out_6476477920434113479[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3031989377508498878) {
  err_fun(nom_x, delta_x, out_3031989377508498878);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7962495483210673319) {
  inv_err_fun(nom_x, true_x, out_7962495483210673319);
}
void pose_H_mod_fun(double *state, double *out_4406747967690405040) {
  H_mod_fun(state, out_4406747967690405040);
}
void pose_f_fun(double *state, double dt, double *out_6968510311653016679) {
  f_fun(state,  dt, out_6968510311653016679);
}
void pose_F_fun(double *state, double dt, double *out_4968396909754683074) {
  F_fun(state,  dt, out_4968396909754683074);
}
void pose_h_4(double *state, double *unused, double *out_3473330481767618507) {
  h_4(state, unused, out_3473330481767618507);
}
void pose_H_4(double *state, double *unused, double *out_8887477720980065841) {
  H_4(state, unused, out_8887477720980065841);
}
void pose_h_10(double *state, double *unused, double *out_5840392467616351208) {
  h_10(state, unused, out_5840392467616351208);
}
void pose_H_10(double *state, double *unused, double *out_721610956022495061) {
  H_10(state, unused, out_721610956022495061);
}
void pose_h_13(double *state, double *unused, double *out_3355286486449602775) {
  h_13(state, unused, out_3355286486449602775);
}
void pose_H_13(double *state, double *unused, double *out_5675203895647733040) {
  H_13(state, unused, out_5675203895647733040);
}
void pose_h_14(double *state, double *unused, double *out_8869001503921146619) {
  h_14(state, unused, out_8869001503921146619);
}
void pose_H_14(double *state, double *unused, double *out_6476477920434113479) {
  H_14(state, unused, out_6476477920434113479);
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
