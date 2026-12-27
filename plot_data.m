clear; clc;

T = readtable('log/exp_num_00_1_weight/data.csv', 'Encoding', 'UTF-8', 'VariableNamingRule', 'preserve');

time = T.('Time[s]');
z_pos = T.('Position[mm]');
Fx = T.('Fx[N]');
Fy = T.('Fy[N]');
Fz = T.('Fz[N]');
Mx = T.('Mx[Nm]');
My = T.('My[Nm]');
Mz = T.('Mz[Nm]');

figure;

% 上段：z_pos（位置）
ax1 = subplot(2, 1, 1);
plot(time, z_pos, 'LineWidth', 1.0);

set_graph_config(ax1, time, z_pos, 1, 5);

ylabel('Position (mm)');
title('Measurement of Mechanism Movement');


% 下段：Fz（力）
ax2 = subplot(2, 1, 2);
plot(time, Fz, 'LineWidth', 1.0);

set_graph_config(ax2, time, Fz, 1, 5);

xlabel('Time (s)');
ylabel('Fz (N)');

% 上下のグラフのX軸（時間）をズーム・移動したときに連動させる
linkaxes([ax1, ax2], 'x');

function set_graph_config(ax, x, y, y_grid, y_label_step)
    ax.FontName = "Times New Roman";
    ax.FontSize = 24;

    ax.Title.FontSize    = 24;
    ax.XLabel.FontSize   = 24;
    ax.XLabel.FontWeight = "bold";
    ax.YLabel.FontSize   = 24;
    ax.YLabel.FontWeight = "bold";

    % X軸：5秒刻みでグリッド、10秒刻みで数字（5秒刻みにしたい場合は 10 を 5 に変更）
    x_min    = 0;
    x_max    = ceil(max(x) / 5) * 5;
    x_ticks  = x_min:5:x_max;
    x_labels = strings(size(x_ticks));

    idx = mod(x_ticks, 10) == 0;
    x_labels(idx) = string(x_ticks(idx));

    ax.XLim           = [x_min, x_max];
    ax.XTickMode      = "manual";
    ax.XTick          = x_ticks;
    ax.XTickLabelMode = "manual";
    ax.XTickLabel     = x_labels;
    ax.XTickLabelRotation = 0;

    % Y軸：最小・最大を y_grid の倍数に丸めてキリのいい位置にグリッドを引く
    y_min    = floor(min(y) / y_grid) * y_grid;
    y_max    = ceil(max(y) / y_grid) * y_grid;
    y_ticks  = y_min:y_grid:y_max;
    y_labels = strings(size(y_ticks));

    idx = abs(mod(y_ticks, y_label_step)) < 1e-9;
    y_labels(idx) = string(y_ticks(idx));

    ax.YLim           = [y_min, y_max];
    ax.YTickMode      = "manual";
    ax.YTick          = y_ticks;
    ax.YTickLabelMode = "manual";
    ax.YTickLabel     = y_labels;

    grid(ax, 'on');
    ax.Layer         = 'top';
    ax.GridColorMode = "manual";
    ax.GridColor     = [0.0, 0.0, 0.0];
    ax.GridAlpha     = 0.35;
end