#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_8070514602672252917) {
   out_8070514602672252917[0] = delta_x[0] + nom_x[0];
   out_8070514602672252917[1] = delta_x[1] + nom_x[1];
   out_8070514602672252917[2] = delta_x[2] + nom_x[2];
   out_8070514602672252917[3] = delta_x[3] + nom_x[3];
   out_8070514602672252917[4] = delta_x[4] + nom_x[4];
   out_8070514602672252917[5] = delta_x[5] + nom_x[5];
   out_8070514602672252917[6] = delta_x[6] + nom_x[6];
   out_8070514602672252917[7] = delta_x[7] + nom_x[7];
   out_8070514602672252917[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1958806834912931646) {
   out_1958806834912931646[0] = -nom_x[0] + true_x[0];
   out_1958806834912931646[1] = -nom_x[1] + true_x[1];
   out_1958806834912931646[2] = -nom_x[2] + true_x[2];
   out_1958806834912931646[3] = -nom_x[3] + true_x[3];
   out_1958806834912931646[4] = -nom_x[4] + true_x[4];
   out_1958806834912931646[5] = -nom_x[5] + true_x[5];
   out_1958806834912931646[6] = -nom_x[6] + true_x[6];
   out_1958806834912931646[7] = -nom_x[7] + true_x[7];
   out_1958806834912931646[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4310925326298704387) {
   out_4310925326298704387[0] = 1.0;
   out_4310925326298704387[1] = 0.0;
   out_4310925326298704387[2] = 0.0;
   out_4310925326298704387[3] = 0.0;
   out_4310925326298704387[4] = 0.0;
   out_4310925326298704387[5] = 0.0;
   out_4310925326298704387[6] = 0.0;
   out_4310925326298704387[7] = 0.0;
   out_4310925326298704387[8] = 0.0;
   out_4310925326298704387[9] = 0.0;
   out_4310925326298704387[10] = 1.0;
   out_4310925326298704387[11] = 0.0;
   out_4310925326298704387[12] = 0.0;
   out_4310925326298704387[13] = 0.0;
   out_4310925326298704387[14] = 0.0;
   out_4310925326298704387[15] = 0.0;
   out_4310925326298704387[16] = 0.0;
   out_4310925326298704387[17] = 0.0;
   out_4310925326298704387[18] = 0.0;
   out_4310925326298704387[19] = 0.0;
   out_4310925326298704387[20] = 1.0;
   out_4310925326298704387[21] = 0.0;
   out_4310925326298704387[22] = 0.0;
   out_4310925326298704387[23] = 0.0;
   out_4310925326298704387[24] = 0.0;
   out_4310925326298704387[25] = 0.0;
   out_4310925326298704387[26] = 0.0;
   out_4310925326298704387[27] = 0.0;
   out_4310925326298704387[28] = 0.0;
   out_4310925326298704387[29] = 0.0;
   out_4310925326298704387[30] = 1.0;
   out_4310925326298704387[31] = 0.0;
   out_4310925326298704387[32] = 0.0;
   out_4310925326298704387[33] = 0.0;
   out_4310925326298704387[34] = 0.0;
   out_4310925326298704387[35] = 0.0;
   out_4310925326298704387[36] = 0.0;
   out_4310925326298704387[37] = 0.0;
   out_4310925326298704387[38] = 0.0;
   out_4310925326298704387[39] = 0.0;
   out_4310925326298704387[40] = 1.0;
   out_4310925326298704387[41] = 0.0;
   out_4310925326298704387[42] = 0.0;
   out_4310925326298704387[43] = 0.0;
   out_4310925326298704387[44] = 0.0;
   out_4310925326298704387[45] = 0.0;
   out_4310925326298704387[46] = 0.0;
   out_4310925326298704387[47] = 0.0;
   out_4310925326298704387[48] = 0.0;
   out_4310925326298704387[49] = 0.0;
   out_4310925326298704387[50] = 1.0;
   out_4310925326298704387[51] = 0.0;
   out_4310925326298704387[52] = 0.0;
   out_4310925326298704387[53] = 0.0;
   out_4310925326298704387[54] = 0.0;
   out_4310925326298704387[55] = 0.0;
   out_4310925326298704387[56] = 0.0;
   out_4310925326298704387[57] = 0.0;
   out_4310925326298704387[58] = 0.0;
   out_4310925326298704387[59] = 0.0;
   out_4310925326298704387[60] = 1.0;
   out_4310925326298704387[61] = 0.0;
   out_4310925326298704387[62] = 0.0;
   out_4310925326298704387[63] = 0.0;
   out_4310925326298704387[64] = 0.0;
   out_4310925326298704387[65] = 0.0;
   out_4310925326298704387[66] = 0.0;
   out_4310925326298704387[67] = 0.0;
   out_4310925326298704387[68] = 0.0;
   out_4310925326298704387[69] = 0.0;
   out_4310925326298704387[70] = 1.0;
   out_4310925326298704387[71] = 0.0;
   out_4310925326298704387[72] = 0.0;
   out_4310925326298704387[73] = 0.0;
   out_4310925326298704387[74] = 0.0;
   out_4310925326298704387[75] = 0.0;
   out_4310925326298704387[76] = 0.0;
   out_4310925326298704387[77] = 0.0;
   out_4310925326298704387[78] = 0.0;
   out_4310925326298704387[79] = 0.0;
   out_4310925326298704387[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4735935960215605453) {
   out_4735935960215605453[0] = state[0];
   out_4735935960215605453[1] = state[1];
   out_4735935960215605453[2] = state[2];
   out_4735935960215605453[3] = state[3];
   out_4735935960215605453[4] = state[4];
   out_4735935960215605453[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4735935960215605453[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4735935960215605453[7] = state[7];
   out_4735935960215605453[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6265065482297901552) {
   out_6265065482297901552[0] = 1;
   out_6265065482297901552[1] = 0;
   out_6265065482297901552[2] = 0;
   out_6265065482297901552[3] = 0;
   out_6265065482297901552[4] = 0;
   out_6265065482297901552[5] = 0;
   out_6265065482297901552[6] = 0;
   out_6265065482297901552[7] = 0;
   out_6265065482297901552[8] = 0;
   out_6265065482297901552[9] = 0;
   out_6265065482297901552[10] = 1;
   out_6265065482297901552[11] = 0;
   out_6265065482297901552[12] = 0;
   out_6265065482297901552[13] = 0;
   out_6265065482297901552[14] = 0;
   out_6265065482297901552[15] = 0;
   out_6265065482297901552[16] = 0;
   out_6265065482297901552[17] = 0;
   out_6265065482297901552[18] = 0;
   out_6265065482297901552[19] = 0;
   out_6265065482297901552[20] = 1;
   out_6265065482297901552[21] = 0;
   out_6265065482297901552[22] = 0;
   out_6265065482297901552[23] = 0;
   out_6265065482297901552[24] = 0;
   out_6265065482297901552[25] = 0;
   out_6265065482297901552[26] = 0;
   out_6265065482297901552[27] = 0;
   out_6265065482297901552[28] = 0;
   out_6265065482297901552[29] = 0;
   out_6265065482297901552[30] = 1;
   out_6265065482297901552[31] = 0;
   out_6265065482297901552[32] = 0;
   out_6265065482297901552[33] = 0;
   out_6265065482297901552[34] = 0;
   out_6265065482297901552[35] = 0;
   out_6265065482297901552[36] = 0;
   out_6265065482297901552[37] = 0;
   out_6265065482297901552[38] = 0;
   out_6265065482297901552[39] = 0;
   out_6265065482297901552[40] = 1;
   out_6265065482297901552[41] = 0;
   out_6265065482297901552[42] = 0;
   out_6265065482297901552[43] = 0;
   out_6265065482297901552[44] = 0;
   out_6265065482297901552[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6265065482297901552[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6265065482297901552[47] = -dt*stiffness_front*state[0]/state[1];
   out_6265065482297901552[48] = -dt*stiffness_front*state[0]/state[1];
   out_6265065482297901552[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6265065482297901552[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6265065482297901552[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6265065482297901552[52] = dt*stiffness_front*state[0]/state[1];
   out_6265065482297901552[53] = -9.8100000000000005*dt;
   out_6265065482297901552[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6265065482297901552[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6265065482297901552[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6265065482297901552[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6265065482297901552[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6265065482297901552[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6265065482297901552[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6265065482297901552[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6265065482297901552[62] = 0;
   out_6265065482297901552[63] = 0;
   out_6265065482297901552[64] = 0;
   out_6265065482297901552[65] = 0;
   out_6265065482297901552[66] = 0;
   out_6265065482297901552[67] = 0;
   out_6265065482297901552[68] = 0;
   out_6265065482297901552[69] = 0;
   out_6265065482297901552[70] = 1;
   out_6265065482297901552[71] = 0;
   out_6265065482297901552[72] = 0;
   out_6265065482297901552[73] = 0;
   out_6265065482297901552[74] = 0;
   out_6265065482297901552[75] = 0;
   out_6265065482297901552[76] = 0;
   out_6265065482297901552[77] = 0;
   out_6265065482297901552[78] = 0;
   out_6265065482297901552[79] = 0;
   out_6265065482297901552[80] = 1;
}
void h_25(double *state, double *unused, double *out_3522090604847417732) {
   out_3522090604847417732[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4882262899613532850) {
   out_4882262899613532850[0] = 0;
   out_4882262899613532850[1] = 0;
   out_4882262899613532850[2] = 0;
   out_4882262899613532850[3] = 0;
   out_4882262899613532850[4] = 0;
   out_4882262899613532850[5] = 0;
   out_4882262899613532850[6] = 1;
   out_4882262899613532850[7] = 0;
   out_4882262899613532850[8] = 0;
}
void h_24(double *state, double *unused, double *out_2194943910556511124) {
   out_2194943910556511124[0] = state[4];
   out_2194943910556511124[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8744159669440030503) {
   out_8744159669440030503[0] = 0;
   out_8744159669440030503[1] = 0;
   out_8744159669440030503[2] = 0;
   out_8744159669440030503[3] = 0;
   out_8744159669440030503[4] = 1;
   out_8744159669440030503[5] = 0;
   out_8744159669440030503[6] = 0;
   out_8744159669440030503[7] = 0;
   out_8744159669440030503[8] = 0;
   out_8744159669440030503[9] = 0;
   out_8744159669440030503[10] = 0;
   out_8744159669440030503[11] = 0;
   out_8744159669440030503[12] = 0;
   out_8744159669440030503[13] = 0;
   out_8744159669440030503[14] = 1;
   out_8744159669440030503[15] = 0;
   out_8744159669440030503[16] = 0;
   out_8744159669440030503[17] = 0;
}
void h_30(double *state, double *unused, double *out_576212693431954132) {
   out_576212693431954132[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5011601846756772920) {
   out_5011601846756772920[0] = 0;
   out_5011601846756772920[1] = 0;
   out_5011601846756772920[2] = 0;
   out_5011601846756772920[3] = 0;
   out_5011601846756772920[4] = 1;
   out_5011601846756772920[5] = 0;
   out_5011601846756772920[6] = 0;
   out_5011601846756772920[7] = 0;
   out_5011601846756772920[8] = 0;
}
void h_26(double *state, double *unused, double *out_1334062838592772942) {
   out_1334062838592772942[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8623766218487589074) {
   out_8623766218487589074[0] = 0;
   out_8623766218487589074[1] = 0;
   out_8623766218487589074[2] = 0;
   out_8623766218487589074[3] = 0;
   out_8623766218487589074[4] = 0;
   out_8623766218487589074[5] = 0;
   out_8623766218487589074[6] = 0;
   out_8623766218487589074[7] = 1;
   out_8623766218487589074[8] = 0;
}
void h_27(double *state, double *unused, double *out_6336490787057292476) {
   out_6336490787057292476[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7186365158557197831) {
   out_7186365158557197831[0] = 0;
   out_7186365158557197831[1] = 0;
   out_7186365158557197831[2] = 0;
   out_7186365158557197831[3] = 1;
   out_7186365158557197831[4] = 0;
   out_7186365158557197831[5] = 0;
   out_7186365158557197831[6] = 0;
   out_7186365158557197831[7] = 0;
   out_7186365158557197831[8] = 0;
}
void h_29(double *state, double *unused, double *out_6061296724772786587) {
   out_6061296724772786587[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4501370502442380736) {
   out_4501370502442380736[0] = 0;
   out_4501370502442380736[1] = 1;
   out_4501370502442380736[2] = 0;
   out_4501370502442380736[3] = 0;
   out_4501370502442380736[4] = 0;
   out_4501370502442380736[5] = 0;
   out_4501370502442380736[6] = 0;
   out_4501370502442380736[7] = 0;
   out_4501370502442380736[8] = 0;
}
void h_28(double *state, double *unused, double *out_458205299498577388) {
   out_458205299498577388[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6936097613861422613) {
   out_6936097613861422613[0] = 1;
   out_6936097613861422613[1] = 0;
   out_6936097613861422613[2] = 0;
   out_6936097613861422613[3] = 0;
   out_6936097613861422613[4] = 0;
   out_6936097613861422613[5] = 0;
   out_6936097613861422613[6] = 0;
   out_6936097613861422613[7] = 0;
   out_6936097613861422613[8] = 0;
}
void h_31(double *state, double *unused, double *out_3246896542562911843) {
   out_3246896542562911843[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4851616937736572422) {
   out_4851616937736572422[0] = 0;
   out_4851616937736572422[1] = 0;
   out_4851616937736572422[2] = 0;
   out_4851616937736572422[3] = 0;
   out_4851616937736572422[4] = 0;
   out_4851616937736572422[5] = 0;
   out_4851616937736572422[6] = 0;
   out_4851616937736572422[7] = 0;
   out_4851616937736572422[8] = 1;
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

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_8070514602672252917) {
  err_fun(nom_x, delta_x, out_8070514602672252917);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1958806834912931646) {
  inv_err_fun(nom_x, true_x, out_1958806834912931646);
}
void car_H_mod_fun(double *state, double *out_4310925326298704387) {
  H_mod_fun(state, out_4310925326298704387);
}
void car_f_fun(double *state, double dt, double *out_4735935960215605453) {
  f_fun(state,  dt, out_4735935960215605453);
}
void car_F_fun(double *state, double dt, double *out_6265065482297901552) {
  F_fun(state,  dt, out_6265065482297901552);
}
void car_h_25(double *state, double *unused, double *out_3522090604847417732) {
  h_25(state, unused, out_3522090604847417732);
}
void car_H_25(double *state, double *unused, double *out_4882262899613532850) {
  H_25(state, unused, out_4882262899613532850);
}
void car_h_24(double *state, double *unused, double *out_2194943910556511124) {
  h_24(state, unused, out_2194943910556511124);
}
void car_H_24(double *state, double *unused, double *out_8744159669440030503) {
  H_24(state, unused, out_8744159669440030503);
}
void car_h_30(double *state, double *unused, double *out_576212693431954132) {
  h_30(state, unused, out_576212693431954132);
}
void car_H_30(double *state, double *unused, double *out_5011601846756772920) {
  H_30(state, unused, out_5011601846756772920);
}
void car_h_26(double *state, double *unused, double *out_1334062838592772942) {
  h_26(state, unused, out_1334062838592772942);
}
void car_H_26(double *state, double *unused, double *out_8623766218487589074) {
  H_26(state, unused, out_8623766218487589074);
}
void car_h_27(double *state, double *unused, double *out_6336490787057292476) {
  h_27(state, unused, out_6336490787057292476);
}
void car_H_27(double *state, double *unused, double *out_7186365158557197831) {
  H_27(state, unused, out_7186365158557197831);
}
void car_h_29(double *state, double *unused, double *out_6061296724772786587) {
  h_29(state, unused, out_6061296724772786587);
}
void car_H_29(double *state, double *unused, double *out_4501370502442380736) {
  H_29(state, unused, out_4501370502442380736);
}
void car_h_28(double *state, double *unused, double *out_458205299498577388) {
  h_28(state, unused, out_458205299498577388);
}
void car_H_28(double *state, double *unused, double *out_6936097613861422613) {
  H_28(state, unused, out_6936097613861422613);
}
void car_h_31(double *state, double *unused, double *out_3246896542562911843) {
  h_31(state, unused, out_3246896542562911843);
}
void car_H_31(double *state, double *unused, double *out_4851616937736572422) {
  H_31(state, unused, out_4851616937736572422);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
