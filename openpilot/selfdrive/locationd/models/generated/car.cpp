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
void err_fun(double *nom_x, double *delta_x, double *out_849359401214677918) {
   out_849359401214677918[0] = delta_x[0] + nom_x[0];
   out_849359401214677918[1] = delta_x[1] + nom_x[1];
   out_849359401214677918[2] = delta_x[2] + nom_x[2];
   out_849359401214677918[3] = delta_x[3] + nom_x[3];
   out_849359401214677918[4] = delta_x[4] + nom_x[4];
   out_849359401214677918[5] = delta_x[5] + nom_x[5];
   out_849359401214677918[6] = delta_x[6] + nom_x[6];
   out_849359401214677918[7] = delta_x[7] + nom_x[7];
   out_849359401214677918[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1466248466861912469) {
   out_1466248466861912469[0] = -nom_x[0] + true_x[0];
   out_1466248466861912469[1] = -nom_x[1] + true_x[1];
   out_1466248466861912469[2] = -nom_x[2] + true_x[2];
   out_1466248466861912469[3] = -nom_x[3] + true_x[3];
   out_1466248466861912469[4] = -nom_x[4] + true_x[4];
   out_1466248466861912469[5] = -nom_x[5] + true_x[5];
   out_1466248466861912469[6] = -nom_x[6] + true_x[6];
   out_1466248466861912469[7] = -nom_x[7] + true_x[7];
   out_1466248466861912469[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1910485976294659521) {
   out_1910485976294659521[0] = 1.0;
   out_1910485976294659521[1] = 0.0;
   out_1910485976294659521[2] = 0.0;
   out_1910485976294659521[3] = 0.0;
   out_1910485976294659521[4] = 0.0;
   out_1910485976294659521[5] = 0.0;
   out_1910485976294659521[6] = 0.0;
   out_1910485976294659521[7] = 0.0;
   out_1910485976294659521[8] = 0.0;
   out_1910485976294659521[9] = 0.0;
   out_1910485976294659521[10] = 1.0;
   out_1910485976294659521[11] = 0.0;
   out_1910485976294659521[12] = 0.0;
   out_1910485976294659521[13] = 0.0;
   out_1910485976294659521[14] = 0.0;
   out_1910485976294659521[15] = 0.0;
   out_1910485976294659521[16] = 0.0;
   out_1910485976294659521[17] = 0.0;
   out_1910485976294659521[18] = 0.0;
   out_1910485976294659521[19] = 0.0;
   out_1910485976294659521[20] = 1.0;
   out_1910485976294659521[21] = 0.0;
   out_1910485976294659521[22] = 0.0;
   out_1910485976294659521[23] = 0.0;
   out_1910485976294659521[24] = 0.0;
   out_1910485976294659521[25] = 0.0;
   out_1910485976294659521[26] = 0.0;
   out_1910485976294659521[27] = 0.0;
   out_1910485976294659521[28] = 0.0;
   out_1910485976294659521[29] = 0.0;
   out_1910485976294659521[30] = 1.0;
   out_1910485976294659521[31] = 0.0;
   out_1910485976294659521[32] = 0.0;
   out_1910485976294659521[33] = 0.0;
   out_1910485976294659521[34] = 0.0;
   out_1910485976294659521[35] = 0.0;
   out_1910485976294659521[36] = 0.0;
   out_1910485976294659521[37] = 0.0;
   out_1910485976294659521[38] = 0.0;
   out_1910485976294659521[39] = 0.0;
   out_1910485976294659521[40] = 1.0;
   out_1910485976294659521[41] = 0.0;
   out_1910485976294659521[42] = 0.0;
   out_1910485976294659521[43] = 0.0;
   out_1910485976294659521[44] = 0.0;
   out_1910485976294659521[45] = 0.0;
   out_1910485976294659521[46] = 0.0;
   out_1910485976294659521[47] = 0.0;
   out_1910485976294659521[48] = 0.0;
   out_1910485976294659521[49] = 0.0;
   out_1910485976294659521[50] = 1.0;
   out_1910485976294659521[51] = 0.0;
   out_1910485976294659521[52] = 0.0;
   out_1910485976294659521[53] = 0.0;
   out_1910485976294659521[54] = 0.0;
   out_1910485976294659521[55] = 0.0;
   out_1910485976294659521[56] = 0.0;
   out_1910485976294659521[57] = 0.0;
   out_1910485976294659521[58] = 0.0;
   out_1910485976294659521[59] = 0.0;
   out_1910485976294659521[60] = 1.0;
   out_1910485976294659521[61] = 0.0;
   out_1910485976294659521[62] = 0.0;
   out_1910485976294659521[63] = 0.0;
   out_1910485976294659521[64] = 0.0;
   out_1910485976294659521[65] = 0.0;
   out_1910485976294659521[66] = 0.0;
   out_1910485976294659521[67] = 0.0;
   out_1910485976294659521[68] = 0.0;
   out_1910485976294659521[69] = 0.0;
   out_1910485976294659521[70] = 1.0;
   out_1910485976294659521[71] = 0.0;
   out_1910485976294659521[72] = 0.0;
   out_1910485976294659521[73] = 0.0;
   out_1910485976294659521[74] = 0.0;
   out_1910485976294659521[75] = 0.0;
   out_1910485976294659521[76] = 0.0;
   out_1910485976294659521[77] = 0.0;
   out_1910485976294659521[78] = 0.0;
   out_1910485976294659521[79] = 0.0;
   out_1910485976294659521[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5835126689051797479) {
   out_5835126689051797479[0] = state[0];
   out_5835126689051797479[1] = state[1];
   out_5835126689051797479[2] = state[2];
   out_5835126689051797479[3] = state[3];
   out_5835126689051797479[4] = state[4];
   out_5835126689051797479[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5835126689051797479[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5835126689051797479[7] = state[7];
   out_5835126689051797479[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7576587655974225801) {
   out_7576587655974225801[0] = 1;
   out_7576587655974225801[1] = 0;
   out_7576587655974225801[2] = 0;
   out_7576587655974225801[3] = 0;
   out_7576587655974225801[4] = 0;
   out_7576587655974225801[5] = 0;
   out_7576587655974225801[6] = 0;
   out_7576587655974225801[7] = 0;
   out_7576587655974225801[8] = 0;
   out_7576587655974225801[9] = 0;
   out_7576587655974225801[10] = 1;
   out_7576587655974225801[11] = 0;
   out_7576587655974225801[12] = 0;
   out_7576587655974225801[13] = 0;
   out_7576587655974225801[14] = 0;
   out_7576587655974225801[15] = 0;
   out_7576587655974225801[16] = 0;
   out_7576587655974225801[17] = 0;
   out_7576587655974225801[18] = 0;
   out_7576587655974225801[19] = 0;
   out_7576587655974225801[20] = 1;
   out_7576587655974225801[21] = 0;
   out_7576587655974225801[22] = 0;
   out_7576587655974225801[23] = 0;
   out_7576587655974225801[24] = 0;
   out_7576587655974225801[25] = 0;
   out_7576587655974225801[26] = 0;
   out_7576587655974225801[27] = 0;
   out_7576587655974225801[28] = 0;
   out_7576587655974225801[29] = 0;
   out_7576587655974225801[30] = 1;
   out_7576587655974225801[31] = 0;
   out_7576587655974225801[32] = 0;
   out_7576587655974225801[33] = 0;
   out_7576587655974225801[34] = 0;
   out_7576587655974225801[35] = 0;
   out_7576587655974225801[36] = 0;
   out_7576587655974225801[37] = 0;
   out_7576587655974225801[38] = 0;
   out_7576587655974225801[39] = 0;
   out_7576587655974225801[40] = 1;
   out_7576587655974225801[41] = 0;
   out_7576587655974225801[42] = 0;
   out_7576587655974225801[43] = 0;
   out_7576587655974225801[44] = 0;
   out_7576587655974225801[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7576587655974225801[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7576587655974225801[47] = -dt*stiffness_front*state[0]/state[1];
   out_7576587655974225801[48] = -dt*stiffness_front*state[0]/state[1];
   out_7576587655974225801[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7576587655974225801[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7576587655974225801[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7576587655974225801[52] = dt*stiffness_front*state[0]/state[1];
   out_7576587655974225801[53] = -9.8100000000000005*dt;
   out_7576587655974225801[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7576587655974225801[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7576587655974225801[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7576587655974225801[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7576587655974225801[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7576587655974225801[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7576587655974225801[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7576587655974225801[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7576587655974225801[62] = 0;
   out_7576587655974225801[63] = 0;
   out_7576587655974225801[64] = 0;
   out_7576587655974225801[65] = 0;
   out_7576587655974225801[66] = 0;
   out_7576587655974225801[67] = 0;
   out_7576587655974225801[68] = 0;
   out_7576587655974225801[69] = 0;
   out_7576587655974225801[70] = 1;
   out_7576587655974225801[71] = 0;
   out_7576587655974225801[72] = 0;
   out_7576587655974225801[73] = 0;
   out_7576587655974225801[74] = 0;
   out_7576587655974225801[75] = 0;
   out_7576587655974225801[76] = 0;
   out_7576587655974225801[77] = 0;
   out_7576587655974225801[78] = 0;
   out_7576587655974225801[79] = 0;
   out_7576587655974225801[80] = 1;
}
void h_25(double *state, double *unused, double *out_96045051028471652) {
   out_96045051028471652[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4547042901310085715) {
   out_4547042901310085715[0] = 0;
   out_4547042901310085715[1] = 0;
   out_4547042901310085715[2] = 0;
   out_4547042901310085715[3] = 0;
   out_4547042901310085715[4] = 0;
   out_4547042901310085715[5] = 0;
   out_4547042901310085715[6] = 1;
   out_4547042901310085715[7] = 0;
   out_4547042901310085715[8] = 0;
}
void h_24(double *state, double *unused, double *out_5192990896441700460) {
   out_5192990896441700460[0] = state[4];
   out_5192990896441700460[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3134014653271676878) {
   out_3134014653271676878[0] = 0;
   out_3134014653271676878[1] = 0;
   out_3134014653271676878[2] = 0;
   out_3134014653271676878[3] = 0;
   out_3134014653271676878[4] = 1;
   out_3134014653271676878[5] = 0;
   out_3134014653271676878[6] = 0;
   out_3134014653271676878[7] = 0;
   out_3134014653271676878[8] = 0;
   out_3134014653271676878[9] = 0;
   out_3134014653271676878[10] = 0;
   out_3134014653271676878[11] = 0;
   out_3134014653271676878[12] = 0;
   out_3134014653271676878[13] = 0;
   out_3134014653271676878[14] = 1;
   out_3134014653271676878[15] = 0;
   out_3134014653271676878[16] = 0;
   out_3134014653271676878[17] = 0;
}
void h_30(double *state, double *unused, double *out_362156311130090010) {
   out_362156311130090010[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2028709942802837088) {
   out_2028709942802837088[0] = 0;
   out_2028709942802837088[1] = 0;
   out_2028709942802837088[2] = 0;
   out_2028709942802837088[3] = 0;
   out_2028709942802837088[4] = 1;
   out_2028709942802837088[5] = 0;
   out_2028709942802837088[6] = 0;
   out_2028709942802837088[7] = 0;
   out_2028709942802837088[8] = 0;
}
void h_26(double *state, double *unused, double *out_5856323144653809996) {
   out_5856323144653809996[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8288546220184141939) {
   out_8288546220184141939[0] = 0;
   out_8288546220184141939[1] = 0;
   out_8288546220184141939[2] = 0;
   out_8288546220184141939[3] = 0;
   out_8288546220184141939[4] = 0;
   out_8288546220184141939[5] = 0;
   out_8288546220184141939[6] = 0;
   out_8288546220184141939[7] = 1;
   out_8288546220184141939[8] = 0;
}
void h_27(double *state, double *unused, double *out_8892354515294468792) {
   out_8892354515294468792[0] = state[3];
}
void H_27(double *state, double *unused, double *out_194884128381106129) {
   out_194884128381106129[0] = 0;
   out_194884128381106129[1] = 0;
   out_194884128381106129[2] = 0;
   out_194884128381106129[3] = 1;
   out_194884128381106129[4] = 0;
   out_194884128381106129[5] = 0;
   out_194884128381106129[6] = 0;
   out_194884128381106129[7] = 0;
   out_194884128381106129[8] = 0;
}
void h_29(double *state, double *unused, double *out_6761197828543939156) {
   out_6761197828543939156[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1518478598488444904) {
   out_1518478598488444904[0] = 0;
   out_1518478598488444904[1] = 1;
   out_1518478598488444904[2] = 0;
   out_1518478598488444904[3] = 0;
   out_1518478598488444904[4] = 0;
   out_1518478598488444904[5] = 0;
   out_1518478598488444904[6] = 0;
   out_1518478598488444904[7] = 0;
   out_1518478598488444904[8] = 0;
}
void h_28(double *state, double *unused, double *out_1158106403269729957) {
   out_1158106403269729957[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6600877615557975478) {
   out_6600877615557975478[0] = 1;
   out_6600877615557975478[1] = 0;
   out_6600877615557975478[2] = 0;
   out_6600877615557975478[3] = 0;
   out_6600877615557975478[4] = 0;
   out_6600877615557975478[5] = 0;
   out_6600877615557975478[6] = 0;
   out_6600877615557975478[7] = 0;
   out_6600877615557975478[8] = 0;
}
void h_31(double *state, double *unused, double *out_253231719379600797) {
   out_253231719379600797[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8914754322417493415) {
   out_8914754322417493415[0] = 0;
   out_8914754322417493415[1] = 0;
   out_8914754322417493415[2] = 0;
   out_8914754322417493415[3] = 0;
   out_8914754322417493415[4] = 0;
   out_8914754322417493415[5] = 0;
   out_8914754322417493415[6] = 0;
   out_8914754322417493415[7] = 0;
   out_8914754322417493415[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_849359401214677918) {
  err_fun(nom_x, delta_x, out_849359401214677918);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1466248466861912469) {
  inv_err_fun(nom_x, true_x, out_1466248466861912469);
}
void car_H_mod_fun(double *state, double *out_1910485976294659521) {
  H_mod_fun(state, out_1910485976294659521);
}
void car_f_fun(double *state, double dt, double *out_5835126689051797479) {
  f_fun(state,  dt, out_5835126689051797479);
}
void car_F_fun(double *state, double dt, double *out_7576587655974225801) {
  F_fun(state,  dt, out_7576587655974225801);
}
void car_h_25(double *state, double *unused, double *out_96045051028471652) {
  h_25(state, unused, out_96045051028471652);
}
void car_H_25(double *state, double *unused, double *out_4547042901310085715) {
  H_25(state, unused, out_4547042901310085715);
}
void car_h_24(double *state, double *unused, double *out_5192990896441700460) {
  h_24(state, unused, out_5192990896441700460);
}
void car_H_24(double *state, double *unused, double *out_3134014653271676878) {
  H_24(state, unused, out_3134014653271676878);
}
void car_h_30(double *state, double *unused, double *out_362156311130090010) {
  h_30(state, unused, out_362156311130090010);
}
void car_H_30(double *state, double *unused, double *out_2028709942802837088) {
  H_30(state, unused, out_2028709942802837088);
}
void car_h_26(double *state, double *unused, double *out_5856323144653809996) {
  h_26(state, unused, out_5856323144653809996);
}
void car_H_26(double *state, double *unused, double *out_8288546220184141939) {
  H_26(state, unused, out_8288546220184141939);
}
void car_h_27(double *state, double *unused, double *out_8892354515294468792) {
  h_27(state, unused, out_8892354515294468792);
}
void car_H_27(double *state, double *unused, double *out_194884128381106129) {
  H_27(state, unused, out_194884128381106129);
}
void car_h_29(double *state, double *unused, double *out_6761197828543939156) {
  h_29(state, unused, out_6761197828543939156);
}
void car_H_29(double *state, double *unused, double *out_1518478598488444904) {
  H_29(state, unused, out_1518478598488444904);
}
void car_h_28(double *state, double *unused, double *out_1158106403269729957) {
  h_28(state, unused, out_1158106403269729957);
}
void car_H_28(double *state, double *unused, double *out_6600877615557975478) {
  H_28(state, unused, out_6600877615557975478);
}
void car_h_31(double *state, double *unused, double *out_253231719379600797) {
  h_31(state, unused, out_253231719379600797);
}
void car_H_31(double *state, double *unused, double *out_8914754322417493415) {
  H_31(state, unused, out_8914754322417493415);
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
