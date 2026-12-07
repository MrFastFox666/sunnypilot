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
void err_fun(double *nom_x, double *delta_x, double *out_1598340682648112582) {
   out_1598340682648112582[0] = delta_x[0] + nom_x[0];
   out_1598340682648112582[1] = delta_x[1] + nom_x[1];
   out_1598340682648112582[2] = delta_x[2] + nom_x[2];
   out_1598340682648112582[3] = delta_x[3] + nom_x[3];
   out_1598340682648112582[4] = delta_x[4] + nom_x[4];
   out_1598340682648112582[5] = delta_x[5] + nom_x[5];
   out_1598340682648112582[6] = delta_x[6] + nom_x[6];
   out_1598340682648112582[7] = delta_x[7] + nom_x[7];
   out_1598340682648112582[8] = delta_x[8] + nom_x[8];
   out_1598340682648112582[9] = delta_x[9] + nom_x[9];
   out_1598340682648112582[10] = delta_x[10] + nom_x[10];
   out_1598340682648112582[11] = delta_x[11] + nom_x[11];
   out_1598340682648112582[12] = delta_x[12] + nom_x[12];
   out_1598340682648112582[13] = delta_x[13] + nom_x[13];
   out_1598340682648112582[14] = delta_x[14] + nom_x[14];
   out_1598340682648112582[15] = delta_x[15] + nom_x[15];
   out_1598340682648112582[16] = delta_x[16] + nom_x[16];
   out_1598340682648112582[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6854085118190807252) {
   out_6854085118190807252[0] = -nom_x[0] + true_x[0];
   out_6854085118190807252[1] = -nom_x[1] + true_x[1];
   out_6854085118190807252[2] = -nom_x[2] + true_x[2];
   out_6854085118190807252[3] = -nom_x[3] + true_x[3];
   out_6854085118190807252[4] = -nom_x[4] + true_x[4];
   out_6854085118190807252[5] = -nom_x[5] + true_x[5];
   out_6854085118190807252[6] = -nom_x[6] + true_x[6];
   out_6854085118190807252[7] = -nom_x[7] + true_x[7];
   out_6854085118190807252[8] = -nom_x[8] + true_x[8];
   out_6854085118190807252[9] = -nom_x[9] + true_x[9];
   out_6854085118190807252[10] = -nom_x[10] + true_x[10];
   out_6854085118190807252[11] = -nom_x[11] + true_x[11];
   out_6854085118190807252[12] = -nom_x[12] + true_x[12];
   out_6854085118190807252[13] = -nom_x[13] + true_x[13];
   out_6854085118190807252[14] = -nom_x[14] + true_x[14];
   out_6854085118190807252[15] = -nom_x[15] + true_x[15];
   out_6854085118190807252[16] = -nom_x[16] + true_x[16];
   out_6854085118190807252[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7276999057711376085) {
   out_7276999057711376085[0] = 1.0;
   out_7276999057711376085[1] = 0.0;
   out_7276999057711376085[2] = 0.0;
   out_7276999057711376085[3] = 0.0;
   out_7276999057711376085[4] = 0.0;
   out_7276999057711376085[5] = 0.0;
   out_7276999057711376085[6] = 0.0;
   out_7276999057711376085[7] = 0.0;
   out_7276999057711376085[8] = 0.0;
   out_7276999057711376085[9] = 0.0;
   out_7276999057711376085[10] = 0.0;
   out_7276999057711376085[11] = 0.0;
   out_7276999057711376085[12] = 0.0;
   out_7276999057711376085[13] = 0.0;
   out_7276999057711376085[14] = 0.0;
   out_7276999057711376085[15] = 0.0;
   out_7276999057711376085[16] = 0.0;
   out_7276999057711376085[17] = 0.0;
   out_7276999057711376085[18] = 0.0;
   out_7276999057711376085[19] = 1.0;
   out_7276999057711376085[20] = 0.0;
   out_7276999057711376085[21] = 0.0;
   out_7276999057711376085[22] = 0.0;
   out_7276999057711376085[23] = 0.0;
   out_7276999057711376085[24] = 0.0;
   out_7276999057711376085[25] = 0.0;
   out_7276999057711376085[26] = 0.0;
   out_7276999057711376085[27] = 0.0;
   out_7276999057711376085[28] = 0.0;
   out_7276999057711376085[29] = 0.0;
   out_7276999057711376085[30] = 0.0;
   out_7276999057711376085[31] = 0.0;
   out_7276999057711376085[32] = 0.0;
   out_7276999057711376085[33] = 0.0;
   out_7276999057711376085[34] = 0.0;
   out_7276999057711376085[35] = 0.0;
   out_7276999057711376085[36] = 0.0;
   out_7276999057711376085[37] = 0.0;
   out_7276999057711376085[38] = 1.0;
   out_7276999057711376085[39] = 0.0;
   out_7276999057711376085[40] = 0.0;
   out_7276999057711376085[41] = 0.0;
   out_7276999057711376085[42] = 0.0;
   out_7276999057711376085[43] = 0.0;
   out_7276999057711376085[44] = 0.0;
   out_7276999057711376085[45] = 0.0;
   out_7276999057711376085[46] = 0.0;
   out_7276999057711376085[47] = 0.0;
   out_7276999057711376085[48] = 0.0;
   out_7276999057711376085[49] = 0.0;
   out_7276999057711376085[50] = 0.0;
   out_7276999057711376085[51] = 0.0;
   out_7276999057711376085[52] = 0.0;
   out_7276999057711376085[53] = 0.0;
   out_7276999057711376085[54] = 0.0;
   out_7276999057711376085[55] = 0.0;
   out_7276999057711376085[56] = 0.0;
   out_7276999057711376085[57] = 1.0;
   out_7276999057711376085[58] = 0.0;
   out_7276999057711376085[59] = 0.0;
   out_7276999057711376085[60] = 0.0;
   out_7276999057711376085[61] = 0.0;
   out_7276999057711376085[62] = 0.0;
   out_7276999057711376085[63] = 0.0;
   out_7276999057711376085[64] = 0.0;
   out_7276999057711376085[65] = 0.0;
   out_7276999057711376085[66] = 0.0;
   out_7276999057711376085[67] = 0.0;
   out_7276999057711376085[68] = 0.0;
   out_7276999057711376085[69] = 0.0;
   out_7276999057711376085[70] = 0.0;
   out_7276999057711376085[71] = 0.0;
   out_7276999057711376085[72] = 0.0;
   out_7276999057711376085[73] = 0.0;
   out_7276999057711376085[74] = 0.0;
   out_7276999057711376085[75] = 0.0;
   out_7276999057711376085[76] = 1.0;
   out_7276999057711376085[77] = 0.0;
   out_7276999057711376085[78] = 0.0;
   out_7276999057711376085[79] = 0.0;
   out_7276999057711376085[80] = 0.0;
   out_7276999057711376085[81] = 0.0;
   out_7276999057711376085[82] = 0.0;
   out_7276999057711376085[83] = 0.0;
   out_7276999057711376085[84] = 0.0;
   out_7276999057711376085[85] = 0.0;
   out_7276999057711376085[86] = 0.0;
   out_7276999057711376085[87] = 0.0;
   out_7276999057711376085[88] = 0.0;
   out_7276999057711376085[89] = 0.0;
   out_7276999057711376085[90] = 0.0;
   out_7276999057711376085[91] = 0.0;
   out_7276999057711376085[92] = 0.0;
   out_7276999057711376085[93] = 0.0;
   out_7276999057711376085[94] = 0.0;
   out_7276999057711376085[95] = 1.0;
   out_7276999057711376085[96] = 0.0;
   out_7276999057711376085[97] = 0.0;
   out_7276999057711376085[98] = 0.0;
   out_7276999057711376085[99] = 0.0;
   out_7276999057711376085[100] = 0.0;
   out_7276999057711376085[101] = 0.0;
   out_7276999057711376085[102] = 0.0;
   out_7276999057711376085[103] = 0.0;
   out_7276999057711376085[104] = 0.0;
   out_7276999057711376085[105] = 0.0;
   out_7276999057711376085[106] = 0.0;
   out_7276999057711376085[107] = 0.0;
   out_7276999057711376085[108] = 0.0;
   out_7276999057711376085[109] = 0.0;
   out_7276999057711376085[110] = 0.0;
   out_7276999057711376085[111] = 0.0;
   out_7276999057711376085[112] = 0.0;
   out_7276999057711376085[113] = 0.0;
   out_7276999057711376085[114] = 1.0;
   out_7276999057711376085[115] = 0.0;
   out_7276999057711376085[116] = 0.0;
   out_7276999057711376085[117] = 0.0;
   out_7276999057711376085[118] = 0.0;
   out_7276999057711376085[119] = 0.0;
   out_7276999057711376085[120] = 0.0;
   out_7276999057711376085[121] = 0.0;
   out_7276999057711376085[122] = 0.0;
   out_7276999057711376085[123] = 0.0;
   out_7276999057711376085[124] = 0.0;
   out_7276999057711376085[125] = 0.0;
   out_7276999057711376085[126] = 0.0;
   out_7276999057711376085[127] = 0.0;
   out_7276999057711376085[128] = 0.0;
   out_7276999057711376085[129] = 0.0;
   out_7276999057711376085[130] = 0.0;
   out_7276999057711376085[131] = 0.0;
   out_7276999057711376085[132] = 0.0;
   out_7276999057711376085[133] = 1.0;
   out_7276999057711376085[134] = 0.0;
   out_7276999057711376085[135] = 0.0;
   out_7276999057711376085[136] = 0.0;
   out_7276999057711376085[137] = 0.0;
   out_7276999057711376085[138] = 0.0;
   out_7276999057711376085[139] = 0.0;
   out_7276999057711376085[140] = 0.0;
   out_7276999057711376085[141] = 0.0;
   out_7276999057711376085[142] = 0.0;
   out_7276999057711376085[143] = 0.0;
   out_7276999057711376085[144] = 0.0;
   out_7276999057711376085[145] = 0.0;
   out_7276999057711376085[146] = 0.0;
   out_7276999057711376085[147] = 0.0;
   out_7276999057711376085[148] = 0.0;
   out_7276999057711376085[149] = 0.0;
   out_7276999057711376085[150] = 0.0;
   out_7276999057711376085[151] = 0.0;
   out_7276999057711376085[152] = 1.0;
   out_7276999057711376085[153] = 0.0;
   out_7276999057711376085[154] = 0.0;
   out_7276999057711376085[155] = 0.0;
   out_7276999057711376085[156] = 0.0;
   out_7276999057711376085[157] = 0.0;
   out_7276999057711376085[158] = 0.0;
   out_7276999057711376085[159] = 0.0;
   out_7276999057711376085[160] = 0.0;
   out_7276999057711376085[161] = 0.0;
   out_7276999057711376085[162] = 0.0;
   out_7276999057711376085[163] = 0.0;
   out_7276999057711376085[164] = 0.0;
   out_7276999057711376085[165] = 0.0;
   out_7276999057711376085[166] = 0.0;
   out_7276999057711376085[167] = 0.0;
   out_7276999057711376085[168] = 0.0;
   out_7276999057711376085[169] = 0.0;
   out_7276999057711376085[170] = 0.0;
   out_7276999057711376085[171] = 1.0;
   out_7276999057711376085[172] = 0.0;
   out_7276999057711376085[173] = 0.0;
   out_7276999057711376085[174] = 0.0;
   out_7276999057711376085[175] = 0.0;
   out_7276999057711376085[176] = 0.0;
   out_7276999057711376085[177] = 0.0;
   out_7276999057711376085[178] = 0.0;
   out_7276999057711376085[179] = 0.0;
   out_7276999057711376085[180] = 0.0;
   out_7276999057711376085[181] = 0.0;
   out_7276999057711376085[182] = 0.0;
   out_7276999057711376085[183] = 0.0;
   out_7276999057711376085[184] = 0.0;
   out_7276999057711376085[185] = 0.0;
   out_7276999057711376085[186] = 0.0;
   out_7276999057711376085[187] = 0.0;
   out_7276999057711376085[188] = 0.0;
   out_7276999057711376085[189] = 0.0;
   out_7276999057711376085[190] = 1.0;
   out_7276999057711376085[191] = 0.0;
   out_7276999057711376085[192] = 0.0;
   out_7276999057711376085[193] = 0.0;
   out_7276999057711376085[194] = 0.0;
   out_7276999057711376085[195] = 0.0;
   out_7276999057711376085[196] = 0.0;
   out_7276999057711376085[197] = 0.0;
   out_7276999057711376085[198] = 0.0;
   out_7276999057711376085[199] = 0.0;
   out_7276999057711376085[200] = 0.0;
   out_7276999057711376085[201] = 0.0;
   out_7276999057711376085[202] = 0.0;
   out_7276999057711376085[203] = 0.0;
   out_7276999057711376085[204] = 0.0;
   out_7276999057711376085[205] = 0.0;
   out_7276999057711376085[206] = 0.0;
   out_7276999057711376085[207] = 0.0;
   out_7276999057711376085[208] = 0.0;
   out_7276999057711376085[209] = 1.0;
   out_7276999057711376085[210] = 0.0;
   out_7276999057711376085[211] = 0.0;
   out_7276999057711376085[212] = 0.0;
   out_7276999057711376085[213] = 0.0;
   out_7276999057711376085[214] = 0.0;
   out_7276999057711376085[215] = 0.0;
   out_7276999057711376085[216] = 0.0;
   out_7276999057711376085[217] = 0.0;
   out_7276999057711376085[218] = 0.0;
   out_7276999057711376085[219] = 0.0;
   out_7276999057711376085[220] = 0.0;
   out_7276999057711376085[221] = 0.0;
   out_7276999057711376085[222] = 0.0;
   out_7276999057711376085[223] = 0.0;
   out_7276999057711376085[224] = 0.0;
   out_7276999057711376085[225] = 0.0;
   out_7276999057711376085[226] = 0.0;
   out_7276999057711376085[227] = 0.0;
   out_7276999057711376085[228] = 1.0;
   out_7276999057711376085[229] = 0.0;
   out_7276999057711376085[230] = 0.0;
   out_7276999057711376085[231] = 0.0;
   out_7276999057711376085[232] = 0.0;
   out_7276999057711376085[233] = 0.0;
   out_7276999057711376085[234] = 0.0;
   out_7276999057711376085[235] = 0.0;
   out_7276999057711376085[236] = 0.0;
   out_7276999057711376085[237] = 0.0;
   out_7276999057711376085[238] = 0.0;
   out_7276999057711376085[239] = 0.0;
   out_7276999057711376085[240] = 0.0;
   out_7276999057711376085[241] = 0.0;
   out_7276999057711376085[242] = 0.0;
   out_7276999057711376085[243] = 0.0;
   out_7276999057711376085[244] = 0.0;
   out_7276999057711376085[245] = 0.0;
   out_7276999057711376085[246] = 0.0;
   out_7276999057711376085[247] = 1.0;
   out_7276999057711376085[248] = 0.0;
   out_7276999057711376085[249] = 0.0;
   out_7276999057711376085[250] = 0.0;
   out_7276999057711376085[251] = 0.0;
   out_7276999057711376085[252] = 0.0;
   out_7276999057711376085[253] = 0.0;
   out_7276999057711376085[254] = 0.0;
   out_7276999057711376085[255] = 0.0;
   out_7276999057711376085[256] = 0.0;
   out_7276999057711376085[257] = 0.0;
   out_7276999057711376085[258] = 0.0;
   out_7276999057711376085[259] = 0.0;
   out_7276999057711376085[260] = 0.0;
   out_7276999057711376085[261] = 0.0;
   out_7276999057711376085[262] = 0.0;
   out_7276999057711376085[263] = 0.0;
   out_7276999057711376085[264] = 0.0;
   out_7276999057711376085[265] = 0.0;
   out_7276999057711376085[266] = 1.0;
   out_7276999057711376085[267] = 0.0;
   out_7276999057711376085[268] = 0.0;
   out_7276999057711376085[269] = 0.0;
   out_7276999057711376085[270] = 0.0;
   out_7276999057711376085[271] = 0.0;
   out_7276999057711376085[272] = 0.0;
   out_7276999057711376085[273] = 0.0;
   out_7276999057711376085[274] = 0.0;
   out_7276999057711376085[275] = 0.0;
   out_7276999057711376085[276] = 0.0;
   out_7276999057711376085[277] = 0.0;
   out_7276999057711376085[278] = 0.0;
   out_7276999057711376085[279] = 0.0;
   out_7276999057711376085[280] = 0.0;
   out_7276999057711376085[281] = 0.0;
   out_7276999057711376085[282] = 0.0;
   out_7276999057711376085[283] = 0.0;
   out_7276999057711376085[284] = 0.0;
   out_7276999057711376085[285] = 1.0;
   out_7276999057711376085[286] = 0.0;
   out_7276999057711376085[287] = 0.0;
   out_7276999057711376085[288] = 0.0;
   out_7276999057711376085[289] = 0.0;
   out_7276999057711376085[290] = 0.0;
   out_7276999057711376085[291] = 0.0;
   out_7276999057711376085[292] = 0.0;
   out_7276999057711376085[293] = 0.0;
   out_7276999057711376085[294] = 0.0;
   out_7276999057711376085[295] = 0.0;
   out_7276999057711376085[296] = 0.0;
   out_7276999057711376085[297] = 0.0;
   out_7276999057711376085[298] = 0.0;
   out_7276999057711376085[299] = 0.0;
   out_7276999057711376085[300] = 0.0;
   out_7276999057711376085[301] = 0.0;
   out_7276999057711376085[302] = 0.0;
   out_7276999057711376085[303] = 0.0;
   out_7276999057711376085[304] = 1.0;
   out_7276999057711376085[305] = 0.0;
   out_7276999057711376085[306] = 0.0;
   out_7276999057711376085[307] = 0.0;
   out_7276999057711376085[308] = 0.0;
   out_7276999057711376085[309] = 0.0;
   out_7276999057711376085[310] = 0.0;
   out_7276999057711376085[311] = 0.0;
   out_7276999057711376085[312] = 0.0;
   out_7276999057711376085[313] = 0.0;
   out_7276999057711376085[314] = 0.0;
   out_7276999057711376085[315] = 0.0;
   out_7276999057711376085[316] = 0.0;
   out_7276999057711376085[317] = 0.0;
   out_7276999057711376085[318] = 0.0;
   out_7276999057711376085[319] = 0.0;
   out_7276999057711376085[320] = 0.0;
   out_7276999057711376085[321] = 0.0;
   out_7276999057711376085[322] = 0.0;
   out_7276999057711376085[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8712532714430798840) {
   out_8712532714430798840[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8712532714430798840[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8712532714430798840[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8712532714430798840[3] = dt*state[12] + state[3];
   out_8712532714430798840[4] = dt*state[13] + state[4];
   out_8712532714430798840[5] = dt*state[14] + state[5];
   out_8712532714430798840[6] = state[6];
   out_8712532714430798840[7] = state[7];
   out_8712532714430798840[8] = state[8];
   out_8712532714430798840[9] = state[9];
   out_8712532714430798840[10] = state[10];
   out_8712532714430798840[11] = state[11];
   out_8712532714430798840[12] = state[12];
   out_8712532714430798840[13] = state[13];
   out_8712532714430798840[14] = state[14];
   out_8712532714430798840[15] = state[15];
   out_8712532714430798840[16] = state[16];
   out_8712532714430798840[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3535297606476746676) {
   out_3535297606476746676[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3535297606476746676[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3535297606476746676[2] = 0;
   out_3535297606476746676[3] = 0;
   out_3535297606476746676[4] = 0;
   out_3535297606476746676[5] = 0;
   out_3535297606476746676[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3535297606476746676[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3535297606476746676[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3535297606476746676[9] = 0;
   out_3535297606476746676[10] = 0;
   out_3535297606476746676[11] = 0;
   out_3535297606476746676[12] = 0;
   out_3535297606476746676[13] = 0;
   out_3535297606476746676[14] = 0;
   out_3535297606476746676[15] = 0;
   out_3535297606476746676[16] = 0;
   out_3535297606476746676[17] = 0;
   out_3535297606476746676[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3535297606476746676[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3535297606476746676[20] = 0;
   out_3535297606476746676[21] = 0;
   out_3535297606476746676[22] = 0;
   out_3535297606476746676[23] = 0;
   out_3535297606476746676[24] = 0;
   out_3535297606476746676[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3535297606476746676[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3535297606476746676[27] = 0;
   out_3535297606476746676[28] = 0;
   out_3535297606476746676[29] = 0;
   out_3535297606476746676[30] = 0;
   out_3535297606476746676[31] = 0;
   out_3535297606476746676[32] = 0;
   out_3535297606476746676[33] = 0;
   out_3535297606476746676[34] = 0;
   out_3535297606476746676[35] = 0;
   out_3535297606476746676[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3535297606476746676[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3535297606476746676[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3535297606476746676[39] = 0;
   out_3535297606476746676[40] = 0;
   out_3535297606476746676[41] = 0;
   out_3535297606476746676[42] = 0;
   out_3535297606476746676[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3535297606476746676[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3535297606476746676[45] = 0;
   out_3535297606476746676[46] = 0;
   out_3535297606476746676[47] = 0;
   out_3535297606476746676[48] = 0;
   out_3535297606476746676[49] = 0;
   out_3535297606476746676[50] = 0;
   out_3535297606476746676[51] = 0;
   out_3535297606476746676[52] = 0;
   out_3535297606476746676[53] = 0;
   out_3535297606476746676[54] = 0;
   out_3535297606476746676[55] = 0;
   out_3535297606476746676[56] = 0;
   out_3535297606476746676[57] = 1;
   out_3535297606476746676[58] = 0;
   out_3535297606476746676[59] = 0;
   out_3535297606476746676[60] = 0;
   out_3535297606476746676[61] = 0;
   out_3535297606476746676[62] = 0;
   out_3535297606476746676[63] = 0;
   out_3535297606476746676[64] = 0;
   out_3535297606476746676[65] = 0;
   out_3535297606476746676[66] = dt;
   out_3535297606476746676[67] = 0;
   out_3535297606476746676[68] = 0;
   out_3535297606476746676[69] = 0;
   out_3535297606476746676[70] = 0;
   out_3535297606476746676[71] = 0;
   out_3535297606476746676[72] = 0;
   out_3535297606476746676[73] = 0;
   out_3535297606476746676[74] = 0;
   out_3535297606476746676[75] = 0;
   out_3535297606476746676[76] = 1;
   out_3535297606476746676[77] = 0;
   out_3535297606476746676[78] = 0;
   out_3535297606476746676[79] = 0;
   out_3535297606476746676[80] = 0;
   out_3535297606476746676[81] = 0;
   out_3535297606476746676[82] = 0;
   out_3535297606476746676[83] = 0;
   out_3535297606476746676[84] = 0;
   out_3535297606476746676[85] = dt;
   out_3535297606476746676[86] = 0;
   out_3535297606476746676[87] = 0;
   out_3535297606476746676[88] = 0;
   out_3535297606476746676[89] = 0;
   out_3535297606476746676[90] = 0;
   out_3535297606476746676[91] = 0;
   out_3535297606476746676[92] = 0;
   out_3535297606476746676[93] = 0;
   out_3535297606476746676[94] = 0;
   out_3535297606476746676[95] = 1;
   out_3535297606476746676[96] = 0;
   out_3535297606476746676[97] = 0;
   out_3535297606476746676[98] = 0;
   out_3535297606476746676[99] = 0;
   out_3535297606476746676[100] = 0;
   out_3535297606476746676[101] = 0;
   out_3535297606476746676[102] = 0;
   out_3535297606476746676[103] = 0;
   out_3535297606476746676[104] = dt;
   out_3535297606476746676[105] = 0;
   out_3535297606476746676[106] = 0;
   out_3535297606476746676[107] = 0;
   out_3535297606476746676[108] = 0;
   out_3535297606476746676[109] = 0;
   out_3535297606476746676[110] = 0;
   out_3535297606476746676[111] = 0;
   out_3535297606476746676[112] = 0;
   out_3535297606476746676[113] = 0;
   out_3535297606476746676[114] = 1;
   out_3535297606476746676[115] = 0;
   out_3535297606476746676[116] = 0;
   out_3535297606476746676[117] = 0;
   out_3535297606476746676[118] = 0;
   out_3535297606476746676[119] = 0;
   out_3535297606476746676[120] = 0;
   out_3535297606476746676[121] = 0;
   out_3535297606476746676[122] = 0;
   out_3535297606476746676[123] = 0;
   out_3535297606476746676[124] = 0;
   out_3535297606476746676[125] = 0;
   out_3535297606476746676[126] = 0;
   out_3535297606476746676[127] = 0;
   out_3535297606476746676[128] = 0;
   out_3535297606476746676[129] = 0;
   out_3535297606476746676[130] = 0;
   out_3535297606476746676[131] = 0;
   out_3535297606476746676[132] = 0;
   out_3535297606476746676[133] = 1;
   out_3535297606476746676[134] = 0;
   out_3535297606476746676[135] = 0;
   out_3535297606476746676[136] = 0;
   out_3535297606476746676[137] = 0;
   out_3535297606476746676[138] = 0;
   out_3535297606476746676[139] = 0;
   out_3535297606476746676[140] = 0;
   out_3535297606476746676[141] = 0;
   out_3535297606476746676[142] = 0;
   out_3535297606476746676[143] = 0;
   out_3535297606476746676[144] = 0;
   out_3535297606476746676[145] = 0;
   out_3535297606476746676[146] = 0;
   out_3535297606476746676[147] = 0;
   out_3535297606476746676[148] = 0;
   out_3535297606476746676[149] = 0;
   out_3535297606476746676[150] = 0;
   out_3535297606476746676[151] = 0;
   out_3535297606476746676[152] = 1;
   out_3535297606476746676[153] = 0;
   out_3535297606476746676[154] = 0;
   out_3535297606476746676[155] = 0;
   out_3535297606476746676[156] = 0;
   out_3535297606476746676[157] = 0;
   out_3535297606476746676[158] = 0;
   out_3535297606476746676[159] = 0;
   out_3535297606476746676[160] = 0;
   out_3535297606476746676[161] = 0;
   out_3535297606476746676[162] = 0;
   out_3535297606476746676[163] = 0;
   out_3535297606476746676[164] = 0;
   out_3535297606476746676[165] = 0;
   out_3535297606476746676[166] = 0;
   out_3535297606476746676[167] = 0;
   out_3535297606476746676[168] = 0;
   out_3535297606476746676[169] = 0;
   out_3535297606476746676[170] = 0;
   out_3535297606476746676[171] = 1;
   out_3535297606476746676[172] = 0;
   out_3535297606476746676[173] = 0;
   out_3535297606476746676[174] = 0;
   out_3535297606476746676[175] = 0;
   out_3535297606476746676[176] = 0;
   out_3535297606476746676[177] = 0;
   out_3535297606476746676[178] = 0;
   out_3535297606476746676[179] = 0;
   out_3535297606476746676[180] = 0;
   out_3535297606476746676[181] = 0;
   out_3535297606476746676[182] = 0;
   out_3535297606476746676[183] = 0;
   out_3535297606476746676[184] = 0;
   out_3535297606476746676[185] = 0;
   out_3535297606476746676[186] = 0;
   out_3535297606476746676[187] = 0;
   out_3535297606476746676[188] = 0;
   out_3535297606476746676[189] = 0;
   out_3535297606476746676[190] = 1;
   out_3535297606476746676[191] = 0;
   out_3535297606476746676[192] = 0;
   out_3535297606476746676[193] = 0;
   out_3535297606476746676[194] = 0;
   out_3535297606476746676[195] = 0;
   out_3535297606476746676[196] = 0;
   out_3535297606476746676[197] = 0;
   out_3535297606476746676[198] = 0;
   out_3535297606476746676[199] = 0;
   out_3535297606476746676[200] = 0;
   out_3535297606476746676[201] = 0;
   out_3535297606476746676[202] = 0;
   out_3535297606476746676[203] = 0;
   out_3535297606476746676[204] = 0;
   out_3535297606476746676[205] = 0;
   out_3535297606476746676[206] = 0;
   out_3535297606476746676[207] = 0;
   out_3535297606476746676[208] = 0;
   out_3535297606476746676[209] = 1;
   out_3535297606476746676[210] = 0;
   out_3535297606476746676[211] = 0;
   out_3535297606476746676[212] = 0;
   out_3535297606476746676[213] = 0;
   out_3535297606476746676[214] = 0;
   out_3535297606476746676[215] = 0;
   out_3535297606476746676[216] = 0;
   out_3535297606476746676[217] = 0;
   out_3535297606476746676[218] = 0;
   out_3535297606476746676[219] = 0;
   out_3535297606476746676[220] = 0;
   out_3535297606476746676[221] = 0;
   out_3535297606476746676[222] = 0;
   out_3535297606476746676[223] = 0;
   out_3535297606476746676[224] = 0;
   out_3535297606476746676[225] = 0;
   out_3535297606476746676[226] = 0;
   out_3535297606476746676[227] = 0;
   out_3535297606476746676[228] = 1;
   out_3535297606476746676[229] = 0;
   out_3535297606476746676[230] = 0;
   out_3535297606476746676[231] = 0;
   out_3535297606476746676[232] = 0;
   out_3535297606476746676[233] = 0;
   out_3535297606476746676[234] = 0;
   out_3535297606476746676[235] = 0;
   out_3535297606476746676[236] = 0;
   out_3535297606476746676[237] = 0;
   out_3535297606476746676[238] = 0;
   out_3535297606476746676[239] = 0;
   out_3535297606476746676[240] = 0;
   out_3535297606476746676[241] = 0;
   out_3535297606476746676[242] = 0;
   out_3535297606476746676[243] = 0;
   out_3535297606476746676[244] = 0;
   out_3535297606476746676[245] = 0;
   out_3535297606476746676[246] = 0;
   out_3535297606476746676[247] = 1;
   out_3535297606476746676[248] = 0;
   out_3535297606476746676[249] = 0;
   out_3535297606476746676[250] = 0;
   out_3535297606476746676[251] = 0;
   out_3535297606476746676[252] = 0;
   out_3535297606476746676[253] = 0;
   out_3535297606476746676[254] = 0;
   out_3535297606476746676[255] = 0;
   out_3535297606476746676[256] = 0;
   out_3535297606476746676[257] = 0;
   out_3535297606476746676[258] = 0;
   out_3535297606476746676[259] = 0;
   out_3535297606476746676[260] = 0;
   out_3535297606476746676[261] = 0;
   out_3535297606476746676[262] = 0;
   out_3535297606476746676[263] = 0;
   out_3535297606476746676[264] = 0;
   out_3535297606476746676[265] = 0;
   out_3535297606476746676[266] = 1;
   out_3535297606476746676[267] = 0;
   out_3535297606476746676[268] = 0;
   out_3535297606476746676[269] = 0;
   out_3535297606476746676[270] = 0;
   out_3535297606476746676[271] = 0;
   out_3535297606476746676[272] = 0;
   out_3535297606476746676[273] = 0;
   out_3535297606476746676[274] = 0;
   out_3535297606476746676[275] = 0;
   out_3535297606476746676[276] = 0;
   out_3535297606476746676[277] = 0;
   out_3535297606476746676[278] = 0;
   out_3535297606476746676[279] = 0;
   out_3535297606476746676[280] = 0;
   out_3535297606476746676[281] = 0;
   out_3535297606476746676[282] = 0;
   out_3535297606476746676[283] = 0;
   out_3535297606476746676[284] = 0;
   out_3535297606476746676[285] = 1;
   out_3535297606476746676[286] = 0;
   out_3535297606476746676[287] = 0;
   out_3535297606476746676[288] = 0;
   out_3535297606476746676[289] = 0;
   out_3535297606476746676[290] = 0;
   out_3535297606476746676[291] = 0;
   out_3535297606476746676[292] = 0;
   out_3535297606476746676[293] = 0;
   out_3535297606476746676[294] = 0;
   out_3535297606476746676[295] = 0;
   out_3535297606476746676[296] = 0;
   out_3535297606476746676[297] = 0;
   out_3535297606476746676[298] = 0;
   out_3535297606476746676[299] = 0;
   out_3535297606476746676[300] = 0;
   out_3535297606476746676[301] = 0;
   out_3535297606476746676[302] = 0;
   out_3535297606476746676[303] = 0;
   out_3535297606476746676[304] = 1;
   out_3535297606476746676[305] = 0;
   out_3535297606476746676[306] = 0;
   out_3535297606476746676[307] = 0;
   out_3535297606476746676[308] = 0;
   out_3535297606476746676[309] = 0;
   out_3535297606476746676[310] = 0;
   out_3535297606476746676[311] = 0;
   out_3535297606476746676[312] = 0;
   out_3535297606476746676[313] = 0;
   out_3535297606476746676[314] = 0;
   out_3535297606476746676[315] = 0;
   out_3535297606476746676[316] = 0;
   out_3535297606476746676[317] = 0;
   out_3535297606476746676[318] = 0;
   out_3535297606476746676[319] = 0;
   out_3535297606476746676[320] = 0;
   out_3535297606476746676[321] = 0;
   out_3535297606476746676[322] = 0;
   out_3535297606476746676[323] = 1;
}
void h_4(double *state, double *unused, double *out_3854399114626339431) {
   out_3854399114626339431[0] = state[6] + state[9];
   out_3854399114626339431[1] = state[7] + state[10];
   out_3854399114626339431[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5321663209246216810) {
   out_5321663209246216810[0] = 0;
   out_5321663209246216810[1] = 0;
   out_5321663209246216810[2] = 0;
   out_5321663209246216810[3] = 0;
   out_5321663209246216810[4] = 0;
   out_5321663209246216810[5] = 0;
   out_5321663209246216810[6] = 1;
   out_5321663209246216810[7] = 0;
   out_5321663209246216810[8] = 0;
   out_5321663209246216810[9] = 1;
   out_5321663209246216810[10] = 0;
   out_5321663209246216810[11] = 0;
   out_5321663209246216810[12] = 0;
   out_5321663209246216810[13] = 0;
   out_5321663209246216810[14] = 0;
   out_5321663209246216810[15] = 0;
   out_5321663209246216810[16] = 0;
   out_5321663209246216810[17] = 0;
   out_5321663209246216810[18] = 0;
   out_5321663209246216810[19] = 0;
   out_5321663209246216810[20] = 0;
   out_5321663209246216810[21] = 0;
   out_5321663209246216810[22] = 0;
   out_5321663209246216810[23] = 0;
   out_5321663209246216810[24] = 0;
   out_5321663209246216810[25] = 1;
   out_5321663209246216810[26] = 0;
   out_5321663209246216810[27] = 0;
   out_5321663209246216810[28] = 1;
   out_5321663209246216810[29] = 0;
   out_5321663209246216810[30] = 0;
   out_5321663209246216810[31] = 0;
   out_5321663209246216810[32] = 0;
   out_5321663209246216810[33] = 0;
   out_5321663209246216810[34] = 0;
   out_5321663209246216810[35] = 0;
   out_5321663209246216810[36] = 0;
   out_5321663209246216810[37] = 0;
   out_5321663209246216810[38] = 0;
   out_5321663209246216810[39] = 0;
   out_5321663209246216810[40] = 0;
   out_5321663209246216810[41] = 0;
   out_5321663209246216810[42] = 0;
   out_5321663209246216810[43] = 0;
   out_5321663209246216810[44] = 1;
   out_5321663209246216810[45] = 0;
   out_5321663209246216810[46] = 0;
   out_5321663209246216810[47] = 1;
   out_5321663209246216810[48] = 0;
   out_5321663209246216810[49] = 0;
   out_5321663209246216810[50] = 0;
   out_5321663209246216810[51] = 0;
   out_5321663209246216810[52] = 0;
   out_5321663209246216810[53] = 0;
}
void h_10(double *state, double *unused, double *out_6452318766239681976) {
   out_6452318766239681976[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6452318766239681976[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6452318766239681976[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2831968147609415017) {
   out_2831968147609415017[0] = 0;
   out_2831968147609415017[1] = 9.8100000000000005*cos(state[1]);
   out_2831968147609415017[2] = 0;
   out_2831968147609415017[3] = 0;
   out_2831968147609415017[4] = -state[8];
   out_2831968147609415017[5] = state[7];
   out_2831968147609415017[6] = 0;
   out_2831968147609415017[7] = state[5];
   out_2831968147609415017[8] = -state[4];
   out_2831968147609415017[9] = 0;
   out_2831968147609415017[10] = 0;
   out_2831968147609415017[11] = 0;
   out_2831968147609415017[12] = 1;
   out_2831968147609415017[13] = 0;
   out_2831968147609415017[14] = 0;
   out_2831968147609415017[15] = 1;
   out_2831968147609415017[16] = 0;
   out_2831968147609415017[17] = 0;
   out_2831968147609415017[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2831968147609415017[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2831968147609415017[20] = 0;
   out_2831968147609415017[21] = state[8];
   out_2831968147609415017[22] = 0;
   out_2831968147609415017[23] = -state[6];
   out_2831968147609415017[24] = -state[5];
   out_2831968147609415017[25] = 0;
   out_2831968147609415017[26] = state[3];
   out_2831968147609415017[27] = 0;
   out_2831968147609415017[28] = 0;
   out_2831968147609415017[29] = 0;
   out_2831968147609415017[30] = 0;
   out_2831968147609415017[31] = 1;
   out_2831968147609415017[32] = 0;
   out_2831968147609415017[33] = 0;
   out_2831968147609415017[34] = 1;
   out_2831968147609415017[35] = 0;
   out_2831968147609415017[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2831968147609415017[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2831968147609415017[38] = 0;
   out_2831968147609415017[39] = -state[7];
   out_2831968147609415017[40] = state[6];
   out_2831968147609415017[41] = 0;
   out_2831968147609415017[42] = state[4];
   out_2831968147609415017[43] = -state[3];
   out_2831968147609415017[44] = 0;
   out_2831968147609415017[45] = 0;
   out_2831968147609415017[46] = 0;
   out_2831968147609415017[47] = 0;
   out_2831968147609415017[48] = 0;
   out_2831968147609415017[49] = 0;
   out_2831968147609415017[50] = 1;
   out_2831968147609415017[51] = 0;
   out_2831968147609415017[52] = 0;
   out_2831968147609415017[53] = 1;
}
void h_13(double *state, double *unused, double *out_6674836496005487053) {
   out_6674836496005487053[0] = state[3];
   out_6674836496005487053[1] = state[4];
   out_6674836496005487053[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8533937034578549611) {
   out_8533937034578549611[0] = 0;
   out_8533937034578549611[1] = 0;
   out_8533937034578549611[2] = 0;
   out_8533937034578549611[3] = 1;
   out_8533937034578549611[4] = 0;
   out_8533937034578549611[5] = 0;
   out_8533937034578549611[6] = 0;
   out_8533937034578549611[7] = 0;
   out_8533937034578549611[8] = 0;
   out_8533937034578549611[9] = 0;
   out_8533937034578549611[10] = 0;
   out_8533937034578549611[11] = 0;
   out_8533937034578549611[12] = 0;
   out_8533937034578549611[13] = 0;
   out_8533937034578549611[14] = 0;
   out_8533937034578549611[15] = 0;
   out_8533937034578549611[16] = 0;
   out_8533937034578549611[17] = 0;
   out_8533937034578549611[18] = 0;
   out_8533937034578549611[19] = 0;
   out_8533937034578549611[20] = 0;
   out_8533937034578549611[21] = 0;
   out_8533937034578549611[22] = 1;
   out_8533937034578549611[23] = 0;
   out_8533937034578549611[24] = 0;
   out_8533937034578549611[25] = 0;
   out_8533937034578549611[26] = 0;
   out_8533937034578549611[27] = 0;
   out_8533937034578549611[28] = 0;
   out_8533937034578549611[29] = 0;
   out_8533937034578549611[30] = 0;
   out_8533937034578549611[31] = 0;
   out_8533937034578549611[32] = 0;
   out_8533937034578549611[33] = 0;
   out_8533937034578549611[34] = 0;
   out_8533937034578549611[35] = 0;
   out_8533937034578549611[36] = 0;
   out_8533937034578549611[37] = 0;
   out_8533937034578549611[38] = 0;
   out_8533937034578549611[39] = 0;
   out_8533937034578549611[40] = 0;
   out_8533937034578549611[41] = 1;
   out_8533937034578549611[42] = 0;
   out_8533937034578549611[43] = 0;
   out_8533937034578549611[44] = 0;
   out_8533937034578549611[45] = 0;
   out_8533937034578549611[46] = 0;
   out_8533937034578549611[47] = 0;
   out_8533937034578549611[48] = 0;
   out_8533937034578549611[49] = 0;
   out_8533937034578549611[50] = 0;
   out_8533937034578549611[51] = 0;
   out_8533937034578549611[52] = 0;
   out_8533937034578549611[53] = 0;
}
void h_14(double *state, double *unused, double *out_6429913571895197949) {
   out_6429913571895197949[0] = state[6];
   out_6429913571895197949[1] = state[7];
   out_6429913571895197949[2] = state[8];
}
void H_14(double *state, double *unused, double *out_9161840008123850277) {
   out_9161840008123850277[0] = 0;
   out_9161840008123850277[1] = 0;
   out_9161840008123850277[2] = 0;
   out_9161840008123850277[3] = 0;
   out_9161840008123850277[4] = 0;
   out_9161840008123850277[5] = 0;
   out_9161840008123850277[6] = 1;
   out_9161840008123850277[7] = 0;
   out_9161840008123850277[8] = 0;
   out_9161840008123850277[9] = 0;
   out_9161840008123850277[10] = 0;
   out_9161840008123850277[11] = 0;
   out_9161840008123850277[12] = 0;
   out_9161840008123850277[13] = 0;
   out_9161840008123850277[14] = 0;
   out_9161840008123850277[15] = 0;
   out_9161840008123850277[16] = 0;
   out_9161840008123850277[17] = 0;
   out_9161840008123850277[18] = 0;
   out_9161840008123850277[19] = 0;
   out_9161840008123850277[20] = 0;
   out_9161840008123850277[21] = 0;
   out_9161840008123850277[22] = 0;
   out_9161840008123850277[23] = 0;
   out_9161840008123850277[24] = 0;
   out_9161840008123850277[25] = 1;
   out_9161840008123850277[26] = 0;
   out_9161840008123850277[27] = 0;
   out_9161840008123850277[28] = 0;
   out_9161840008123850277[29] = 0;
   out_9161840008123850277[30] = 0;
   out_9161840008123850277[31] = 0;
   out_9161840008123850277[32] = 0;
   out_9161840008123850277[33] = 0;
   out_9161840008123850277[34] = 0;
   out_9161840008123850277[35] = 0;
   out_9161840008123850277[36] = 0;
   out_9161840008123850277[37] = 0;
   out_9161840008123850277[38] = 0;
   out_9161840008123850277[39] = 0;
   out_9161840008123850277[40] = 0;
   out_9161840008123850277[41] = 0;
   out_9161840008123850277[42] = 0;
   out_9161840008123850277[43] = 0;
   out_9161840008123850277[44] = 1;
   out_9161840008123850277[45] = 0;
   out_9161840008123850277[46] = 0;
   out_9161840008123850277[47] = 0;
   out_9161840008123850277[48] = 0;
   out_9161840008123850277[49] = 0;
   out_9161840008123850277[50] = 0;
   out_9161840008123850277[51] = 0;
   out_9161840008123850277[52] = 0;
   out_9161840008123850277[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1598340682648112582) {
  err_fun(nom_x, delta_x, out_1598340682648112582);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6854085118190807252) {
  inv_err_fun(nom_x, true_x, out_6854085118190807252);
}
void pose_H_mod_fun(double *state, double *out_7276999057711376085) {
  H_mod_fun(state, out_7276999057711376085);
}
void pose_f_fun(double *state, double dt, double *out_8712532714430798840) {
  f_fun(state,  dt, out_8712532714430798840);
}
void pose_F_fun(double *state, double dt, double *out_3535297606476746676) {
  F_fun(state,  dt, out_3535297606476746676);
}
void pose_h_4(double *state, double *unused, double *out_3854399114626339431) {
  h_4(state, unused, out_3854399114626339431);
}
void pose_H_4(double *state, double *unused, double *out_5321663209246216810) {
  H_4(state, unused, out_5321663209246216810);
}
void pose_h_10(double *state, double *unused, double *out_6452318766239681976) {
  h_10(state, unused, out_6452318766239681976);
}
void pose_H_10(double *state, double *unused, double *out_2831968147609415017) {
  H_10(state, unused, out_2831968147609415017);
}
void pose_h_13(double *state, double *unused, double *out_6674836496005487053) {
  h_13(state, unused, out_6674836496005487053);
}
void pose_H_13(double *state, double *unused, double *out_8533937034578549611) {
  H_13(state, unused, out_8533937034578549611);
}
void pose_h_14(double *state, double *unused, double *out_6429913571895197949) {
  h_14(state, unused, out_6429913571895197949);
}
void pose_H_14(double *state, double *unused, double *out_9161840008123850277) {
  H_14(state, unused, out_9161840008123850277);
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
