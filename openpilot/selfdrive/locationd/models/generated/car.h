#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_8070514602672252917);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1958806834912931646);
void car_H_mod_fun(double *state, double *out_4310925326298704387);
void car_f_fun(double *state, double dt, double *out_4735935960215605453);
void car_F_fun(double *state, double dt, double *out_6265065482297901552);
void car_h_25(double *state, double *unused, double *out_3522090604847417732);
void car_H_25(double *state, double *unused, double *out_4882262899613532850);
void car_h_24(double *state, double *unused, double *out_2194943910556511124);
void car_H_24(double *state, double *unused, double *out_8744159669440030503);
void car_h_30(double *state, double *unused, double *out_576212693431954132);
void car_H_30(double *state, double *unused, double *out_5011601846756772920);
void car_h_26(double *state, double *unused, double *out_1334062838592772942);
void car_H_26(double *state, double *unused, double *out_8623766218487589074);
void car_h_27(double *state, double *unused, double *out_6336490787057292476);
void car_H_27(double *state, double *unused, double *out_7186365158557197831);
void car_h_29(double *state, double *unused, double *out_6061296724772786587);
void car_H_29(double *state, double *unused, double *out_4501370502442380736);
void car_h_28(double *state, double *unused, double *out_458205299498577388);
void car_H_28(double *state, double *unused, double *out_6936097613861422613);
void car_h_31(double *state, double *unused, double *out_3246896542562911843);
void car_H_31(double *state, double *unused, double *out_4851616937736572422);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}