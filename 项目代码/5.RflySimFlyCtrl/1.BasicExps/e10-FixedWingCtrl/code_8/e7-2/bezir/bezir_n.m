function [x, y, t] = bezir_n(points)
    syms t;
    % check points size
    n = length(points) - 1;

    % calculate k
    k = [1 1];
    for i = 1 : (n - 1)
        a = zeros(1, i+2);
        a = conv(k, [1 1]);
        clear k;
        k = a;
    end

    % 计算t

    for i = 1 : (n + 1)
        if i == 1 
            j = i - 1;
            ft = (1 - t).^(n - j).*(t.^j);
            x = points(1, i) * k(i) * ft;
            y = points(2, i) * k(i) * ft;
        else         
            j = i - 1;
            ft = (1 - t).^(n - j).*(t.^j);
            x = x + points(1, i) * k(i) * ft;
            y = y + points(2, i) * k(i) * ft;
        end
    end
end
