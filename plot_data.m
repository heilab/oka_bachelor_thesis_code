clear; clc;

T = readtable('log/exp_num_2/data.csv', 'Encoding', 'UTF-8', 'VariableNamingRule', 'preserve');

time = T.('Time[s]');
z_pos = T.('Position[mm]');
Fx = T.('Fx[N]');
Fy = T.('Fy[N]');
Fz = T.('Fz[N]');
Mx = T.('Mx[Nm]');
My = T.('My[Nm]');
Mz = T.('Mz[Nm]');

plot(time, z_pos, 'LineWidth',1.0);
grid on;
xlabel('time[s]');
ylabel('position of mechanism[mm]');
title('measurment of mechanism movement');

