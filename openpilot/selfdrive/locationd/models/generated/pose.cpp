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
void err_fun(double *nom_x, double *delta_x, double *out_7561766220343272824) {
   out_7561766220343272824[0] = delta_x[0] + nom_x[0];
   out_7561766220343272824[1] = delta_x[1] + nom_x[1];
   out_7561766220343272824[2] = delta_x[2] + nom_x[2];
   out_7561766220343272824[3] = delta_x[3] + nom_x[3];
   out_7561766220343272824[4] = delta_x[4] + nom_x[4];
   out_7561766220343272824[5] = delta_x[5] + nom_x[5];
   out_7561766220343272824[6] = delta_x[6] + nom_x[6];
   out_7561766220343272824[7] = delta_x[7] + nom_x[7];
   out_7561766220343272824[8] = delta_x[8] + nom_x[8];
   out_7561766220343272824[9] = delta_x[9] + nom_x[9];
   out_7561766220343272824[10] = delta_x[10] + nom_x[10];
   out_7561766220343272824[11] = delta_x[11] + nom_x[11];
   out_7561766220343272824[12] = delta_x[12] + nom_x[12];
   out_7561766220343272824[13] = delta_x[13] + nom_x[13];
   out_7561766220343272824[14] = delta_x[14] + nom_x[14];
   out_7561766220343272824[15] = delta_x[15] + nom_x[15];
   out_7561766220343272824[16] = delta_x[16] + nom_x[16];
   out_7561766220343272824[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8408252922263136312) {
   out_8408252922263136312[0] = -nom_x[0] + true_x[0];
   out_8408252922263136312[1] = -nom_x[1] + true_x[1];
   out_8408252922263136312[2] = -nom_x[2] + true_x[2];
   out_8408252922263136312[3] = -nom_x[3] + true_x[3];
   out_8408252922263136312[4] = -nom_x[4] + true_x[4];
   out_8408252922263136312[5] = -nom_x[5] + true_x[5];
   out_8408252922263136312[6] = -nom_x[6] + true_x[6];
   out_8408252922263136312[7] = -nom_x[7] + true_x[7];
   out_8408252922263136312[8] = -nom_x[8] + true_x[8];
   out_8408252922263136312[9] = -nom_x[9] + true_x[9];
   out_8408252922263136312[10] = -nom_x[10] + true_x[10];
   out_8408252922263136312[11] = -nom_x[11] + true_x[11];
   out_8408252922263136312[12] = -nom_x[12] + true_x[12];
   out_8408252922263136312[13] = -nom_x[13] + true_x[13];
   out_8408252922263136312[14] = -nom_x[14] + true_x[14];
   out_8408252922263136312[15] = -nom_x[15] + true_x[15];
   out_8408252922263136312[16] = -nom_x[16] + true_x[16];
   out_8408252922263136312[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8170455992515732280) {
   out_8170455992515732280[0] = 1.0;
   out_8170455992515732280[1] = 0.0;
   out_8170455992515732280[2] = 0.0;
   out_8170455992515732280[3] = 0.0;
   out_8170455992515732280[4] = 0.0;
   out_8170455992515732280[5] = 0.0;
   out_8170455992515732280[6] = 0.0;
   out_8170455992515732280[7] = 0.0;
   out_8170455992515732280[8] = 0.0;
   out_8170455992515732280[9] = 0.0;
   out_8170455992515732280[10] = 0.0;
   out_8170455992515732280[11] = 0.0;
   out_8170455992515732280[12] = 0.0;
   out_8170455992515732280[13] = 0.0;
   out_8170455992515732280[14] = 0.0;
   out_8170455992515732280[15] = 0.0;
   out_8170455992515732280[16] = 0.0;
   out_8170455992515732280[17] = 0.0;
   out_8170455992515732280[18] = 0.0;
   out_8170455992515732280[19] = 1.0;
   out_8170455992515732280[20] = 0.0;
   out_8170455992515732280[21] = 0.0;
   out_8170455992515732280[22] = 0.0;
   out_8170455992515732280[23] = 0.0;
   out_8170455992515732280[24] = 0.0;
   out_8170455992515732280[25] = 0.0;
   out_8170455992515732280[26] = 0.0;
   out_8170455992515732280[27] = 0.0;
   out_8170455992515732280[28] = 0.0;
   out_8170455992515732280[29] = 0.0;
   out_8170455992515732280[30] = 0.0;
   out_8170455992515732280[31] = 0.0;
   out_8170455992515732280[32] = 0.0;
   out_8170455992515732280[33] = 0.0;
   out_8170455992515732280[34] = 0.0;
   out_8170455992515732280[35] = 0.0;
   out_8170455992515732280[36] = 0.0;
   out_8170455992515732280[37] = 0.0;
   out_8170455992515732280[38] = 1.0;
   out_8170455992515732280[39] = 0.0;
   out_8170455992515732280[40] = 0.0;
   out_8170455992515732280[41] = 0.0;
   out_8170455992515732280[42] = 0.0;
   out_8170455992515732280[43] = 0.0;
   out_8170455992515732280[44] = 0.0;
   out_8170455992515732280[45] = 0.0;
   out_8170455992515732280[46] = 0.0;
   out_8170455992515732280[47] = 0.0;
   out_8170455992515732280[48] = 0.0;
   out_8170455992515732280[49] = 0.0;
   out_8170455992515732280[50] = 0.0;
   out_8170455992515732280[51] = 0.0;
   out_8170455992515732280[52] = 0.0;
   out_8170455992515732280[53] = 0.0;
   out_8170455992515732280[54] = 0.0;
   out_8170455992515732280[55] = 0.0;
   out_8170455992515732280[56] = 0.0;
   out_8170455992515732280[57] = 1.0;
   out_8170455992515732280[58] = 0.0;
   out_8170455992515732280[59] = 0.0;
   out_8170455992515732280[60] = 0.0;
   out_8170455992515732280[61] = 0.0;
   out_8170455992515732280[62] = 0.0;
   out_8170455992515732280[63] = 0.0;
   out_8170455992515732280[64] = 0.0;
   out_8170455992515732280[65] = 0.0;
   out_8170455992515732280[66] = 0.0;
   out_8170455992515732280[67] = 0.0;
   out_8170455992515732280[68] = 0.0;
   out_8170455992515732280[69] = 0.0;
   out_8170455992515732280[70] = 0.0;
   out_8170455992515732280[71] = 0.0;
   out_8170455992515732280[72] = 0.0;
   out_8170455992515732280[73] = 0.0;
   out_8170455992515732280[74] = 0.0;
   out_8170455992515732280[75] = 0.0;
   out_8170455992515732280[76] = 1.0;
   out_8170455992515732280[77] = 0.0;
   out_8170455992515732280[78] = 0.0;
   out_8170455992515732280[79] = 0.0;
   out_8170455992515732280[80] = 0.0;
   out_8170455992515732280[81] = 0.0;
   out_8170455992515732280[82] = 0.0;
   out_8170455992515732280[83] = 0.0;
   out_8170455992515732280[84] = 0.0;
   out_8170455992515732280[85] = 0.0;
   out_8170455992515732280[86] = 0.0;
   out_8170455992515732280[87] = 0.0;
   out_8170455992515732280[88] = 0.0;
   out_8170455992515732280[89] = 0.0;
   out_8170455992515732280[90] = 0.0;
   out_8170455992515732280[91] = 0.0;
   out_8170455992515732280[92] = 0.0;
   out_8170455992515732280[93] = 0.0;
   out_8170455992515732280[94] = 0.0;
   out_8170455992515732280[95] = 1.0;
   out_8170455992515732280[96] = 0.0;
   out_8170455992515732280[97] = 0.0;
   out_8170455992515732280[98] = 0.0;
   out_8170455992515732280[99] = 0.0;
   out_8170455992515732280[100] = 0.0;
   out_8170455992515732280[101] = 0.0;
   out_8170455992515732280[102] = 0.0;
   out_8170455992515732280[103] = 0.0;
   out_8170455992515732280[104] = 0.0;
   out_8170455992515732280[105] = 0.0;
   out_8170455992515732280[106] = 0.0;
   out_8170455992515732280[107] = 0.0;
   out_8170455992515732280[108] = 0.0;
   out_8170455992515732280[109] = 0.0;
   out_8170455992515732280[110] = 0.0;
   out_8170455992515732280[111] = 0.0;
   out_8170455992515732280[112] = 0.0;
   out_8170455992515732280[113] = 0.0;
   out_8170455992515732280[114] = 1.0;
   out_8170455992515732280[115] = 0.0;
   out_8170455992515732280[116] = 0.0;
   out_8170455992515732280[117] = 0.0;
   out_8170455992515732280[118] = 0.0;
   out_8170455992515732280[119] = 0.0;
   out_8170455992515732280[120] = 0.0;
   out_8170455992515732280[121] = 0.0;
   out_8170455992515732280[122] = 0.0;
   out_8170455992515732280[123] = 0.0;
   out_8170455992515732280[124] = 0.0;
   out_8170455992515732280[125] = 0.0;
   out_8170455992515732280[126] = 0.0;
   out_8170455992515732280[127] = 0.0;
   out_8170455992515732280[128] = 0.0;
   out_8170455992515732280[129] = 0.0;
   out_8170455992515732280[130] = 0.0;
   out_8170455992515732280[131] = 0.0;
   out_8170455992515732280[132] = 0.0;
   out_8170455992515732280[133] = 1.0;
   out_8170455992515732280[134] = 0.0;
   out_8170455992515732280[135] = 0.0;
   out_8170455992515732280[136] = 0.0;
   out_8170455992515732280[137] = 0.0;
   out_8170455992515732280[138] = 0.0;
   out_8170455992515732280[139] = 0.0;
   out_8170455992515732280[140] = 0.0;
   out_8170455992515732280[141] = 0.0;
   out_8170455992515732280[142] = 0.0;
   out_8170455992515732280[143] = 0.0;
   out_8170455992515732280[144] = 0.0;
   out_8170455992515732280[145] = 0.0;
   out_8170455992515732280[146] = 0.0;
   out_8170455992515732280[147] = 0.0;
   out_8170455992515732280[148] = 0.0;
   out_8170455992515732280[149] = 0.0;
   out_8170455992515732280[150] = 0.0;
   out_8170455992515732280[151] = 0.0;
   out_8170455992515732280[152] = 1.0;
   out_8170455992515732280[153] = 0.0;
   out_8170455992515732280[154] = 0.0;
   out_8170455992515732280[155] = 0.0;
   out_8170455992515732280[156] = 0.0;
   out_8170455992515732280[157] = 0.0;
   out_8170455992515732280[158] = 0.0;
   out_8170455992515732280[159] = 0.0;
   out_8170455992515732280[160] = 0.0;
   out_8170455992515732280[161] = 0.0;
   out_8170455992515732280[162] = 0.0;
   out_8170455992515732280[163] = 0.0;
   out_8170455992515732280[164] = 0.0;
   out_8170455992515732280[165] = 0.0;
   out_8170455992515732280[166] = 0.0;
   out_8170455992515732280[167] = 0.0;
   out_8170455992515732280[168] = 0.0;
   out_8170455992515732280[169] = 0.0;
   out_8170455992515732280[170] = 0.0;
   out_8170455992515732280[171] = 1.0;
   out_8170455992515732280[172] = 0.0;
   out_8170455992515732280[173] = 0.0;
   out_8170455992515732280[174] = 0.0;
   out_8170455992515732280[175] = 0.0;
   out_8170455992515732280[176] = 0.0;
   out_8170455992515732280[177] = 0.0;
   out_8170455992515732280[178] = 0.0;
   out_8170455992515732280[179] = 0.0;
   out_8170455992515732280[180] = 0.0;
   out_8170455992515732280[181] = 0.0;
   out_8170455992515732280[182] = 0.0;
   out_8170455992515732280[183] = 0.0;
   out_8170455992515732280[184] = 0.0;
   out_8170455992515732280[185] = 0.0;
   out_8170455992515732280[186] = 0.0;
   out_8170455992515732280[187] = 0.0;
   out_8170455992515732280[188] = 0.0;
   out_8170455992515732280[189] = 0.0;
   out_8170455992515732280[190] = 1.0;
   out_8170455992515732280[191] = 0.0;
   out_8170455992515732280[192] = 0.0;
   out_8170455992515732280[193] = 0.0;
   out_8170455992515732280[194] = 0.0;
   out_8170455992515732280[195] = 0.0;
   out_8170455992515732280[196] = 0.0;
   out_8170455992515732280[197] = 0.0;
   out_8170455992515732280[198] = 0.0;
   out_8170455992515732280[199] = 0.0;
   out_8170455992515732280[200] = 0.0;
   out_8170455992515732280[201] = 0.0;
   out_8170455992515732280[202] = 0.0;
   out_8170455992515732280[203] = 0.0;
   out_8170455992515732280[204] = 0.0;
   out_8170455992515732280[205] = 0.0;
   out_8170455992515732280[206] = 0.0;
   out_8170455992515732280[207] = 0.0;
   out_8170455992515732280[208] = 0.0;
   out_8170455992515732280[209] = 1.0;
   out_8170455992515732280[210] = 0.0;
   out_8170455992515732280[211] = 0.0;
   out_8170455992515732280[212] = 0.0;
   out_8170455992515732280[213] = 0.0;
   out_8170455992515732280[214] = 0.0;
   out_8170455992515732280[215] = 0.0;
   out_8170455992515732280[216] = 0.0;
   out_8170455992515732280[217] = 0.0;
   out_8170455992515732280[218] = 0.0;
   out_8170455992515732280[219] = 0.0;
   out_8170455992515732280[220] = 0.0;
   out_8170455992515732280[221] = 0.0;
   out_8170455992515732280[222] = 0.0;
   out_8170455992515732280[223] = 0.0;
   out_8170455992515732280[224] = 0.0;
   out_8170455992515732280[225] = 0.0;
   out_8170455992515732280[226] = 0.0;
   out_8170455992515732280[227] = 0.0;
   out_8170455992515732280[228] = 1.0;
   out_8170455992515732280[229] = 0.0;
   out_8170455992515732280[230] = 0.0;
   out_8170455992515732280[231] = 0.0;
   out_8170455992515732280[232] = 0.0;
   out_8170455992515732280[233] = 0.0;
   out_8170455992515732280[234] = 0.0;
   out_8170455992515732280[235] = 0.0;
   out_8170455992515732280[236] = 0.0;
   out_8170455992515732280[237] = 0.0;
   out_8170455992515732280[238] = 0.0;
   out_8170455992515732280[239] = 0.0;
   out_8170455992515732280[240] = 0.0;
   out_8170455992515732280[241] = 0.0;
   out_8170455992515732280[242] = 0.0;
   out_8170455992515732280[243] = 0.0;
   out_8170455992515732280[244] = 0.0;
   out_8170455992515732280[245] = 0.0;
   out_8170455992515732280[246] = 0.0;
   out_8170455992515732280[247] = 1.0;
   out_8170455992515732280[248] = 0.0;
   out_8170455992515732280[249] = 0.0;
   out_8170455992515732280[250] = 0.0;
   out_8170455992515732280[251] = 0.0;
   out_8170455992515732280[252] = 0.0;
   out_8170455992515732280[253] = 0.0;
   out_8170455992515732280[254] = 0.0;
   out_8170455992515732280[255] = 0.0;
   out_8170455992515732280[256] = 0.0;
   out_8170455992515732280[257] = 0.0;
   out_8170455992515732280[258] = 0.0;
   out_8170455992515732280[259] = 0.0;
   out_8170455992515732280[260] = 0.0;
   out_8170455992515732280[261] = 0.0;
   out_8170455992515732280[262] = 0.0;
   out_8170455992515732280[263] = 0.0;
   out_8170455992515732280[264] = 0.0;
   out_8170455992515732280[265] = 0.0;
   out_8170455992515732280[266] = 1.0;
   out_8170455992515732280[267] = 0.0;
   out_8170455992515732280[268] = 0.0;
   out_8170455992515732280[269] = 0.0;
   out_8170455992515732280[270] = 0.0;
   out_8170455992515732280[271] = 0.0;
   out_8170455992515732280[272] = 0.0;
   out_8170455992515732280[273] = 0.0;
   out_8170455992515732280[274] = 0.0;
   out_8170455992515732280[275] = 0.0;
   out_8170455992515732280[276] = 0.0;
   out_8170455992515732280[277] = 0.0;
   out_8170455992515732280[278] = 0.0;
   out_8170455992515732280[279] = 0.0;
   out_8170455992515732280[280] = 0.0;
   out_8170455992515732280[281] = 0.0;
   out_8170455992515732280[282] = 0.0;
   out_8170455992515732280[283] = 0.0;
   out_8170455992515732280[284] = 0.0;
   out_8170455992515732280[285] = 1.0;
   out_8170455992515732280[286] = 0.0;
   out_8170455992515732280[287] = 0.0;
   out_8170455992515732280[288] = 0.0;
   out_8170455992515732280[289] = 0.0;
   out_8170455992515732280[290] = 0.0;
   out_8170455992515732280[291] = 0.0;
   out_8170455992515732280[292] = 0.0;
   out_8170455992515732280[293] = 0.0;
   out_8170455992515732280[294] = 0.0;
   out_8170455992515732280[295] = 0.0;
   out_8170455992515732280[296] = 0.0;
   out_8170455992515732280[297] = 0.0;
   out_8170455992515732280[298] = 0.0;
   out_8170455992515732280[299] = 0.0;
   out_8170455992515732280[300] = 0.0;
   out_8170455992515732280[301] = 0.0;
   out_8170455992515732280[302] = 0.0;
   out_8170455992515732280[303] = 0.0;
   out_8170455992515732280[304] = 1.0;
   out_8170455992515732280[305] = 0.0;
   out_8170455992515732280[306] = 0.0;
   out_8170455992515732280[307] = 0.0;
   out_8170455992515732280[308] = 0.0;
   out_8170455992515732280[309] = 0.0;
   out_8170455992515732280[310] = 0.0;
   out_8170455992515732280[311] = 0.0;
   out_8170455992515732280[312] = 0.0;
   out_8170455992515732280[313] = 0.0;
   out_8170455992515732280[314] = 0.0;
   out_8170455992515732280[315] = 0.0;
   out_8170455992515732280[316] = 0.0;
   out_8170455992515732280[317] = 0.0;
   out_8170455992515732280[318] = 0.0;
   out_8170455992515732280[319] = 0.0;
   out_8170455992515732280[320] = 0.0;
   out_8170455992515732280[321] = 0.0;
   out_8170455992515732280[322] = 0.0;
   out_8170455992515732280[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5357715841887330231) {
   out_5357715841887330231[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5357715841887330231[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5357715841887330231[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5357715841887330231[3] = dt*state[12] + state[3];
   out_5357715841887330231[4] = dt*state[13] + state[4];
   out_5357715841887330231[5] = dt*state[14] + state[5];
   out_5357715841887330231[6] = state[6];
   out_5357715841887330231[7] = state[7];
   out_5357715841887330231[8] = state[8];
   out_5357715841887330231[9] = state[9];
   out_5357715841887330231[10] = state[10];
   out_5357715841887330231[11] = state[11];
   out_5357715841887330231[12] = state[12];
   out_5357715841887330231[13] = state[13];
   out_5357715841887330231[14] = state[14];
   out_5357715841887330231[15] = state[15];
   out_5357715841887330231[16] = state[16];
   out_5357715841887330231[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6851607585438007019) {
   out_6851607585438007019[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6851607585438007019[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6851607585438007019[2] = 0;
   out_6851607585438007019[3] = 0;
   out_6851607585438007019[4] = 0;
   out_6851607585438007019[5] = 0;
   out_6851607585438007019[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6851607585438007019[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6851607585438007019[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6851607585438007019[9] = 0;
   out_6851607585438007019[10] = 0;
   out_6851607585438007019[11] = 0;
   out_6851607585438007019[12] = 0;
   out_6851607585438007019[13] = 0;
   out_6851607585438007019[14] = 0;
   out_6851607585438007019[15] = 0;
   out_6851607585438007019[16] = 0;
   out_6851607585438007019[17] = 0;
   out_6851607585438007019[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6851607585438007019[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6851607585438007019[20] = 0;
   out_6851607585438007019[21] = 0;
   out_6851607585438007019[22] = 0;
   out_6851607585438007019[23] = 0;
   out_6851607585438007019[24] = 0;
   out_6851607585438007019[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6851607585438007019[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6851607585438007019[27] = 0;
   out_6851607585438007019[28] = 0;
   out_6851607585438007019[29] = 0;
   out_6851607585438007019[30] = 0;
   out_6851607585438007019[31] = 0;
   out_6851607585438007019[32] = 0;
   out_6851607585438007019[33] = 0;
   out_6851607585438007019[34] = 0;
   out_6851607585438007019[35] = 0;
   out_6851607585438007019[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6851607585438007019[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6851607585438007019[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6851607585438007019[39] = 0;
   out_6851607585438007019[40] = 0;
   out_6851607585438007019[41] = 0;
   out_6851607585438007019[42] = 0;
   out_6851607585438007019[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6851607585438007019[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6851607585438007019[45] = 0;
   out_6851607585438007019[46] = 0;
   out_6851607585438007019[47] = 0;
   out_6851607585438007019[48] = 0;
   out_6851607585438007019[49] = 0;
   out_6851607585438007019[50] = 0;
   out_6851607585438007019[51] = 0;
   out_6851607585438007019[52] = 0;
   out_6851607585438007019[53] = 0;
   out_6851607585438007019[54] = 0;
   out_6851607585438007019[55] = 0;
   out_6851607585438007019[56] = 0;
   out_6851607585438007019[57] = 1;
   out_6851607585438007019[58] = 0;
   out_6851607585438007019[59] = 0;
   out_6851607585438007019[60] = 0;
   out_6851607585438007019[61] = 0;
   out_6851607585438007019[62] = 0;
   out_6851607585438007019[63] = 0;
   out_6851607585438007019[64] = 0;
   out_6851607585438007019[65] = 0;
   out_6851607585438007019[66] = dt;
   out_6851607585438007019[67] = 0;
   out_6851607585438007019[68] = 0;
   out_6851607585438007019[69] = 0;
   out_6851607585438007019[70] = 0;
   out_6851607585438007019[71] = 0;
   out_6851607585438007019[72] = 0;
   out_6851607585438007019[73] = 0;
   out_6851607585438007019[74] = 0;
   out_6851607585438007019[75] = 0;
   out_6851607585438007019[76] = 1;
   out_6851607585438007019[77] = 0;
   out_6851607585438007019[78] = 0;
   out_6851607585438007019[79] = 0;
   out_6851607585438007019[80] = 0;
   out_6851607585438007019[81] = 0;
   out_6851607585438007019[82] = 0;
   out_6851607585438007019[83] = 0;
   out_6851607585438007019[84] = 0;
   out_6851607585438007019[85] = dt;
   out_6851607585438007019[86] = 0;
   out_6851607585438007019[87] = 0;
   out_6851607585438007019[88] = 0;
   out_6851607585438007019[89] = 0;
   out_6851607585438007019[90] = 0;
   out_6851607585438007019[91] = 0;
   out_6851607585438007019[92] = 0;
   out_6851607585438007019[93] = 0;
   out_6851607585438007019[94] = 0;
   out_6851607585438007019[95] = 1;
   out_6851607585438007019[96] = 0;
   out_6851607585438007019[97] = 0;
   out_6851607585438007019[98] = 0;
   out_6851607585438007019[99] = 0;
   out_6851607585438007019[100] = 0;
   out_6851607585438007019[101] = 0;
   out_6851607585438007019[102] = 0;
   out_6851607585438007019[103] = 0;
   out_6851607585438007019[104] = dt;
   out_6851607585438007019[105] = 0;
   out_6851607585438007019[106] = 0;
   out_6851607585438007019[107] = 0;
   out_6851607585438007019[108] = 0;
   out_6851607585438007019[109] = 0;
   out_6851607585438007019[110] = 0;
   out_6851607585438007019[111] = 0;
   out_6851607585438007019[112] = 0;
   out_6851607585438007019[113] = 0;
   out_6851607585438007019[114] = 1;
   out_6851607585438007019[115] = 0;
   out_6851607585438007019[116] = 0;
   out_6851607585438007019[117] = 0;
   out_6851607585438007019[118] = 0;
   out_6851607585438007019[119] = 0;
   out_6851607585438007019[120] = 0;
   out_6851607585438007019[121] = 0;
   out_6851607585438007019[122] = 0;
   out_6851607585438007019[123] = 0;
   out_6851607585438007019[124] = 0;
   out_6851607585438007019[125] = 0;
   out_6851607585438007019[126] = 0;
   out_6851607585438007019[127] = 0;
   out_6851607585438007019[128] = 0;
   out_6851607585438007019[129] = 0;
   out_6851607585438007019[130] = 0;
   out_6851607585438007019[131] = 0;
   out_6851607585438007019[132] = 0;
   out_6851607585438007019[133] = 1;
   out_6851607585438007019[134] = 0;
   out_6851607585438007019[135] = 0;
   out_6851607585438007019[136] = 0;
   out_6851607585438007019[137] = 0;
   out_6851607585438007019[138] = 0;
   out_6851607585438007019[139] = 0;
   out_6851607585438007019[140] = 0;
   out_6851607585438007019[141] = 0;
   out_6851607585438007019[142] = 0;
   out_6851607585438007019[143] = 0;
   out_6851607585438007019[144] = 0;
   out_6851607585438007019[145] = 0;
   out_6851607585438007019[146] = 0;
   out_6851607585438007019[147] = 0;
   out_6851607585438007019[148] = 0;
   out_6851607585438007019[149] = 0;
   out_6851607585438007019[150] = 0;
   out_6851607585438007019[151] = 0;
   out_6851607585438007019[152] = 1;
   out_6851607585438007019[153] = 0;
   out_6851607585438007019[154] = 0;
   out_6851607585438007019[155] = 0;
   out_6851607585438007019[156] = 0;
   out_6851607585438007019[157] = 0;
   out_6851607585438007019[158] = 0;
   out_6851607585438007019[159] = 0;
   out_6851607585438007019[160] = 0;
   out_6851607585438007019[161] = 0;
   out_6851607585438007019[162] = 0;
   out_6851607585438007019[163] = 0;
   out_6851607585438007019[164] = 0;
   out_6851607585438007019[165] = 0;
   out_6851607585438007019[166] = 0;
   out_6851607585438007019[167] = 0;
   out_6851607585438007019[168] = 0;
   out_6851607585438007019[169] = 0;
   out_6851607585438007019[170] = 0;
   out_6851607585438007019[171] = 1;
   out_6851607585438007019[172] = 0;
   out_6851607585438007019[173] = 0;
   out_6851607585438007019[174] = 0;
   out_6851607585438007019[175] = 0;
   out_6851607585438007019[176] = 0;
   out_6851607585438007019[177] = 0;
   out_6851607585438007019[178] = 0;
   out_6851607585438007019[179] = 0;
   out_6851607585438007019[180] = 0;
   out_6851607585438007019[181] = 0;
   out_6851607585438007019[182] = 0;
   out_6851607585438007019[183] = 0;
   out_6851607585438007019[184] = 0;
   out_6851607585438007019[185] = 0;
   out_6851607585438007019[186] = 0;
   out_6851607585438007019[187] = 0;
   out_6851607585438007019[188] = 0;
   out_6851607585438007019[189] = 0;
   out_6851607585438007019[190] = 1;
   out_6851607585438007019[191] = 0;
   out_6851607585438007019[192] = 0;
   out_6851607585438007019[193] = 0;
   out_6851607585438007019[194] = 0;
   out_6851607585438007019[195] = 0;
   out_6851607585438007019[196] = 0;
   out_6851607585438007019[197] = 0;
   out_6851607585438007019[198] = 0;
   out_6851607585438007019[199] = 0;
   out_6851607585438007019[200] = 0;
   out_6851607585438007019[201] = 0;
   out_6851607585438007019[202] = 0;
   out_6851607585438007019[203] = 0;
   out_6851607585438007019[204] = 0;
   out_6851607585438007019[205] = 0;
   out_6851607585438007019[206] = 0;
   out_6851607585438007019[207] = 0;
   out_6851607585438007019[208] = 0;
   out_6851607585438007019[209] = 1;
   out_6851607585438007019[210] = 0;
   out_6851607585438007019[211] = 0;
   out_6851607585438007019[212] = 0;
   out_6851607585438007019[213] = 0;
   out_6851607585438007019[214] = 0;
   out_6851607585438007019[215] = 0;
   out_6851607585438007019[216] = 0;
   out_6851607585438007019[217] = 0;
   out_6851607585438007019[218] = 0;
   out_6851607585438007019[219] = 0;
   out_6851607585438007019[220] = 0;
   out_6851607585438007019[221] = 0;
   out_6851607585438007019[222] = 0;
   out_6851607585438007019[223] = 0;
   out_6851607585438007019[224] = 0;
   out_6851607585438007019[225] = 0;
   out_6851607585438007019[226] = 0;
   out_6851607585438007019[227] = 0;
   out_6851607585438007019[228] = 1;
   out_6851607585438007019[229] = 0;
   out_6851607585438007019[230] = 0;
   out_6851607585438007019[231] = 0;
   out_6851607585438007019[232] = 0;
   out_6851607585438007019[233] = 0;
   out_6851607585438007019[234] = 0;
   out_6851607585438007019[235] = 0;
   out_6851607585438007019[236] = 0;
   out_6851607585438007019[237] = 0;
   out_6851607585438007019[238] = 0;
   out_6851607585438007019[239] = 0;
   out_6851607585438007019[240] = 0;
   out_6851607585438007019[241] = 0;
   out_6851607585438007019[242] = 0;
   out_6851607585438007019[243] = 0;
   out_6851607585438007019[244] = 0;
   out_6851607585438007019[245] = 0;
   out_6851607585438007019[246] = 0;
   out_6851607585438007019[247] = 1;
   out_6851607585438007019[248] = 0;
   out_6851607585438007019[249] = 0;
   out_6851607585438007019[250] = 0;
   out_6851607585438007019[251] = 0;
   out_6851607585438007019[252] = 0;
   out_6851607585438007019[253] = 0;
   out_6851607585438007019[254] = 0;
   out_6851607585438007019[255] = 0;
   out_6851607585438007019[256] = 0;
   out_6851607585438007019[257] = 0;
   out_6851607585438007019[258] = 0;
   out_6851607585438007019[259] = 0;
   out_6851607585438007019[260] = 0;
   out_6851607585438007019[261] = 0;
   out_6851607585438007019[262] = 0;
   out_6851607585438007019[263] = 0;
   out_6851607585438007019[264] = 0;
   out_6851607585438007019[265] = 0;
   out_6851607585438007019[266] = 1;
   out_6851607585438007019[267] = 0;
   out_6851607585438007019[268] = 0;
   out_6851607585438007019[269] = 0;
   out_6851607585438007019[270] = 0;
   out_6851607585438007019[271] = 0;
   out_6851607585438007019[272] = 0;
   out_6851607585438007019[273] = 0;
   out_6851607585438007019[274] = 0;
   out_6851607585438007019[275] = 0;
   out_6851607585438007019[276] = 0;
   out_6851607585438007019[277] = 0;
   out_6851607585438007019[278] = 0;
   out_6851607585438007019[279] = 0;
   out_6851607585438007019[280] = 0;
   out_6851607585438007019[281] = 0;
   out_6851607585438007019[282] = 0;
   out_6851607585438007019[283] = 0;
   out_6851607585438007019[284] = 0;
   out_6851607585438007019[285] = 1;
   out_6851607585438007019[286] = 0;
   out_6851607585438007019[287] = 0;
   out_6851607585438007019[288] = 0;
   out_6851607585438007019[289] = 0;
   out_6851607585438007019[290] = 0;
   out_6851607585438007019[291] = 0;
   out_6851607585438007019[292] = 0;
   out_6851607585438007019[293] = 0;
   out_6851607585438007019[294] = 0;
   out_6851607585438007019[295] = 0;
   out_6851607585438007019[296] = 0;
   out_6851607585438007019[297] = 0;
   out_6851607585438007019[298] = 0;
   out_6851607585438007019[299] = 0;
   out_6851607585438007019[300] = 0;
   out_6851607585438007019[301] = 0;
   out_6851607585438007019[302] = 0;
   out_6851607585438007019[303] = 0;
   out_6851607585438007019[304] = 1;
   out_6851607585438007019[305] = 0;
   out_6851607585438007019[306] = 0;
   out_6851607585438007019[307] = 0;
   out_6851607585438007019[308] = 0;
   out_6851607585438007019[309] = 0;
   out_6851607585438007019[310] = 0;
   out_6851607585438007019[311] = 0;
   out_6851607585438007019[312] = 0;
   out_6851607585438007019[313] = 0;
   out_6851607585438007019[314] = 0;
   out_6851607585438007019[315] = 0;
   out_6851607585438007019[316] = 0;
   out_6851607585438007019[317] = 0;
   out_6851607585438007019[318] = 0;
   out_6851607585438007019[319] = 0;
   out_6851607585438007019[320] = 0;
   out_6851607585438007019[321] = 0;
   out_6851607585438007019[322] = 0;
   out_6851607585438007019[323] = 1;
}
void h_4(double *state, double *unused, double *out_4262139769934675404) {
   out_4262139769934675404[0] = state[6] + state[9];
   out_4262139769934675404[1] = state[7] + state[10];
   out_4262139769934675404[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3194041796762622185) {
   out_3194041796762622185[0] = 0;
   out_3194041796762622185[1] = 0;
   out_3194041796762622185[2] = 0;
   out_3194041796762622185[3] = 0;
   out_3194041796762622185[4] = 0;
   out_3194041796762622185[5] = 0;
   out_3194041796762622185[6] = 1;
   out_3194041796762622185[7] = 0;
   out_3194041796762622185[8] = 0;
   out_3194041796762622185[9] = 1;
   out_3194041796762622185[10] = 0;
   out_3194041796762622185[11] = 0;
   out_3194041796762622185[12] = 0;
   out_3194041796762622185[13] = 0;
   out_3194041796762622185[14] = 0;
   out_3194041796762622185[15] = 0;
   out_3194041796762622185[16] = 0;
   out_3194041796762622185[17] = 0;
   out_3194041796762622185[18] = 0;
   out_3194041796762622185[19] = 0;
   out_3194041796762622185[20] = 0;
   out_3194041796762622185[21] = 0;
   out_3194041796762622185[22] = 0;
   out_3194041796762622185[23] = 0;
   out_3194041796762622185[24] = 0;
   out_3194041796762622185[25] = 1;
   out_3194041796762622185[26] = 0;
   out_3194041796762622185[27] = 0;
   out_3194041796762622185[28] = 1;
   out_3194041796762622185[29] = 0;
   out_3194041796762622185[30] = 0;
   out_3194041796762622185[31] = 0;
   out_3194041796762622185[32] = 0;
   out_3194041796762622185[33] = 0;
   out_3194041796762622185[34] = 0;
   out_3194041796762622185[35] = 0;
   out_3194041796762622185[36] = 0;
   out_3194041796762622185[37] = 0;
   out_3194041796762622185[38] = 0;
   out_3194041796762622185[39] = 0;
   out_3194041796762622185[40] = 0;
   out_3194041796762622185[41] = 0;
   out_3194041796762622185[42] = 0;
   out_3194041796762622185[43] = 0;
   out_3194041796762622185[44] = 1;
   out_3194041796762622185[45] = 0;
   out_3194041796762622185[46] = 0;
   out_3194041796762622185[47] = 1;
   out_3194041796762622185[48] = 0;
   out_3194041796762622185[49] = 0;
   out_3194041796762622185[50] = 0;
   out_3194041796762622185[51] = 0;
   out_3194041796762622185[52] = 0;
   out_3194041796762622185[53] = 0;
}
void h_10(double *state, double *unused, double *out_6023935731410432466) {
   out_6023935731410432466[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6023935731410432466[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6023935731410432466[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_499395875428807034) {
   out_499395875428807034[0] = 0;
   out_499395875428807034[1] = 9.8100000000000005*cos(state[1]);
   out_499395875428807034[2] = 0;
   out_499395875428807034[3] = 0;
   out_499395875428807034[4] = -state[8];
   out_499395875428807034[5] = state[7];
   out_499395875428807034[6] = 0;
   out_499395875428807034[7] = state[5];
   out_499395875428807034[8] = -state[4];
   out_499395875428807034[9] = 0;
   out_499395875428807034[10] = 0;
   out_499395875428807034[11] = 0;
   out_499395875428807034[12] = 1;
   out_499395875428807034[13] = 0;
   out_499395875428807034[14] = 0;
   out_499395875428807034[15] = 1;
   out_499395875428807034[16] = 0;
   out_499395875428807034[17] = 0;
   out_499395875428807034[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_499395875428807034[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_499395875428807034[20] = 0;
   out_499395875428807034[21] = state[8];
   out_499395875428807034[22] = 0;
   out_499395875428807034[23] = -state[6];
   out_499395875428807034[24] = -state[5];
   out_499395875428807034[25] = 0;
   out_499395875428807034[26] = state[3];
   out_499395875428807034[27] = 0;
   out_499395875428807034[28] = 0;
   out_499395875428807034[29] = 0;
   out_499395875428807034[30] = 0;
   out_499395875428807034[31] = 1;
   out_499395875428807034[32] = 0;
   out_499395875428807034[33] = 0;
   out_499395875428807034[34] = 1;
   out_499395875428807034[35] = 0;
   out_499395875428807034[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_499395875428807034[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_499395875428807034[38] = 0;
   out_499395875428807034[39] = -state[7];
   out_499395875428807034[40] = state[6];
   out_499395875428807034[41] = 0;
   out_499395875428807034[42] = state[4];
   out_499395875428807034[43] = -state[3];
   out_499395875428807034[44] = 0;
   out_499395875428807034[45] = 0;
   out_499395875428807034[46] = 0;
   out_499395875428807034[47] = 0;
   out_499395875428807034[48] = 0;
   out_499395875428807034[49] = 0;
   out_499395875428807034[50] = 1;
   out_499395875428807034[51] = 0;
   out_499395875428807034[52] = 0;
   out_499395875428807034[53] = 1;
}
void h_13(double *state, double *unused, double *out_7920538221569295287) {
   out_7920538221569295287[0] = state[3];
   out_7920538221569295287[1] = state[4];
   out_7920538221569295287[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7642071068630228502) {
   out_7642071068630228502[0] = 0;
   out_7642071068630228502[1] = 0;
   out_7642071068630228502[2] = 0;
   out_7642071068630228502[3] = 1;
   out_7642071068630228502[4] = 0;
   out_7642071068630228502[5] = 0;
   out_7642071068630228502[6] = 0;
   out_7642071068630228502[7] = 0;
   out_7642071068630228502[8] = 0;
   out_7642071068630228502[9] = 0;
   out_7642071068630228502[10] = 0;
   out_7642071068630228502[11] = 0;
   out_7642071068630228502[12] = 0;
   out_7642071068630228502[13] = 0;
   out_7642071068630228502[14] = 0;
   out_7642071068630228502[15] = 0;
   out_7642071068630228502[16] = 0;
   out_7642071068630228502[17] = 0;
   out_7642071068630228502[18] = 0;
   out_7642071068630228502[19] = 0;
   out_7642071068630228502[20] = 0;
   out_7642071068630228502[21] = 0;
   out_7642071068630228502[22] = 1;
   out_7642071068630228502[23] = 0;
   out_7642071068630228502[24] = 0;
   out_7642071068630228502[25] = 0;
   out_7642071068630228502[26] = 0;
   out_7642071068630228502[27] = 0;
   out_7642071068630228502[28] = 0;
   out_7642071068630228502[29] = 0;
   out_7642071068630228502[30] = 0;
   out_7642071068630228502[31] = 0;
   out_7642071068630228502[32] = 0;
   out_7642071068630228502[33] = 0;
   out_7642071068630228502[34] = 0;
   out_7642071068630228502[35] = 0;
   out_7642071068630228502[36] = 0;
   out_7642071068630228502[37] = 0;
   out_7642071068630228502[38] = 0;
   out_7642071068630228502[39] = 0;
   out_7642071068630228502[40] = 0;
   out_7642071068630228502[41] = 1;
   out_7642071068630228502[42] = 0;
   out_7642071068630228502[43] = 0;
   out_7642071068630228502[44] = 0;
   out_7642071068630228502[45] = 0;
   out_7642071068630228502[46] = 0;
   out_7642071068630228502[47] = 0;
   out_7642071068630228502[48] = 0;
   out_7642071068630228502[49] = 0;
   out_7642071068630228502[50] = 0;
   out_7642071068630228502[51] = 0;
   out_7642071068630228502[52] = 0;
   out_7642071068630228502[53] = 0;
}
void h_14(double *state, double *unused, double *out_2103956035583148795) {
   out_2103956035583148795[0] = state[6];
   out_2103956035583148795[1] = state[7];
   out_2103956035583148795[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7157282653102106714) {
   out_7157282653102106714[0] = 0;
   out_7157282653102106714[1] = 0;
   out_7157282653102106714[2] = 0;
   out_7157282653102106714[3] = 0;
   out_7157282653102106714[4] = 0;
   out_7157282653102106714[5] = 0;
   out_7157282653102106714[6] = 1;
   out_7157282653102106714[7] = 0;
   out_7157282653102106714[8] = 0;
   out_7157282653102106714[9] = 0;
   out_7157282653102106714[10] = 0;
   out_7157282653102106714[11] = 0;
   out_7157282653102106714[12] = 0;
   out_7157282653102106714[13] = 0;
   out_7157282653102106714[14] = 0;
   out_7157282653102106714[15] = 0;
   out_7157282653102106714[16] = 0;
   out_7157282653102106714[17] = 0;
   out_7157282653102106714[18] = 0;
   out_7157282653102106714[19] = 0;
   out_7157282653102106714[20] = 0;
   out_7157282653102106714[21] = 0;
   out_7157282653102106714[22] = 0;
   out_7157282653102106714[23] = 0;
   out_7157282653102106714[24] = 0;
   out_7157282653102106714[25] = 1;
   out_7157282653102106714[26] = 0;
   out_7157282653102106714[27] = 0;
   out_7157282653102106714[28] = 0;
   out_7157282653102106714[29] = 0;
   out_7157282653102106714[30] = 0;
   out_7157282653102106714[31] = 0;
   out_7157282653102106714[32] = 0;
   out_7157282653102106714[33] = 0;
   out_7157282653102106714[34] = 0;
   out_7157282653102106714[35] = 0;
   out_7157282653102106714[36] = 0;
   out_7157282653102106714[37] = 0;
   out_7157282653102106714[38] = 0;
   out_7157282653102106714[39] = 0;
   out_7157282653102106714[40] = 0;
   out_7157282653102106714[41] = 0;
   out_7157282653102106714[42] = 0;
   out_7157282653102106714[43] = 0;
   out_7157282653102106714[44] = 1;
   out_7157282653102106714[45] = 0;
   out_7157282653102106714[46] = 0;
   out_7157282653102106714[47] = 0;
   out_7157282653102106714[48] = 0;
   out_7157282653102106714[49] = 0;
   out_7157282653102106714[50] = 0;
   out_7157282653102106714[51] = 0;
   out_7157282653102106714[52] = 0;
   out_7157282653102106714[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7561766220343272824) {
  err_fun(nom_x, delta_x, out_7561766220343272824);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8408252922263136312) {
  inv_err_fun(nom_x, true_x, out_8408252922263136312);
}
void pose_H_mod_fun(double *state, double *out_8170455992515732280) {
  H_mod_fun(state, out_8170455992515732280);
}
void pose_f_fun(double *state, double dt, double *out_5357715841887330231) {
  f_fun(state,  dt, out_5357715841887330231);
}
void pose_F_fun(double *state, double dt, double *out_6851607585438007019) {
  F_fun(state,  dt, out_6851607585438007019);
}
void pose_h_4(double *state, double *unused, double *out_4262139769934675404) {
  h_4(state, unused, out_4262139769934675404);
}
void pose_H_4(double *state, double *unused, double *out_3194041796762622185) {
  H_4(state, unused, out_3194041796762622185);
}
void pose_h_10(double *state, double *unused, double *out_6023935731410432466) {
  h_10(state, unused, out_6023935731410432466);
}
void pose_H_10(double *state, double *unused, double *out_499395875428807034) {
  H_10(state, unused, out_499395875428807034);
}
void pose_h_13(double *state, double *unused, double *out_7920538221569295287) {
  h_13(state, unused, out_7920538221569295287);
}
void pose_H_13(double *state, double *unused, double *out_7642071068630228502) {
  H_13(state, unused, out_7642071068630228502);
}
void pose_h_14(double *state, double *unused, double *out_2103956035583148795) {
  h_14(state, unused, out_2103956035583148795);
}
void pose_H_14(double *state, double *unused, double *out_7157282653102106714) {
  H_14(state, unused, out_7157282653102106714);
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
