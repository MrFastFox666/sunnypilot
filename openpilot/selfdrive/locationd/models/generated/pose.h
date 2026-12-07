#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1598340682648112582);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6854085118190807252);
void pose_H_mod_fun(double *state, double *out_7276999057711376085);
void pose_f_fun(double *state, double dt, double *out_8712532714430798840);
void pose_F_fun(double *state, double dt, double *out_3535297606476746676);
void pose_h_4(double *state, double *unused, double *out_3854399114626339431);
void pose_H_4(double *state, double *unused, double *out_5321663209246216810);
void pose_h_10(double *state, double *unused, double *out_6452318766239681976);
void pose_H_10(double *state, double *unused, double *out_2831968147609415017);
void pose_h_13(double *state, double *unused, double *out_6674836496005487053);
void pose_H_13(double *state, double *unused, double *out_8533937034578549611);
void pose_h_14(double *state, double *unused, double *out_6429913571895197949);
void pose_H_14(double *state, double *unused, double *out_9161840008123850277);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}