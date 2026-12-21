% Script para visualizar la respuesta en frecuencia desde la respuesta
% impulso generada desde vuestro código C compilado en escritorio
% DSP 24-25
% Germán Ramos 18/11/2024

fs = 48000;
out_file = 'out_imp.txt';       % fichero de salida con la respuesta impulso

while (1)   % bucle infinito

    if isfile(out_file)
        sos_imp = load(out_file);
        figure(1);
        plot(sos_imp(1:100));      % visualización impulso en el tiempo, ajustar rango
        xlabel('muestras');
        
        %Escala logaritmica
        figure(2);
        W=logspace(-5,pi,1024);
        [H,Wd]=freqz(sos_imp,1,W);
        semilogx(W*fs/2/pi/1,20*log10(abs(H)),'r'); % visualización respuesta en frecuencia en log y dB
        axis([20 20000 -40 10]);
        grid;
        xlabel('frecuencia (Hz)');
        ylabel('dB');
        
        %{
        %Escala lineal
        figure(2);

        [H,f] = freqz(sos_imp,1,1024,fs);
        
        plot(f/1000,20*log10(abs(H)),'r');
        grid on;
        
        xlim([0 20]);
        xticks([0 5 10 15 20]);
        ylim([-60 10]);
        
        xlabel('frecuencia (kHz)');
        ylabel('dB');
        %}
        end

    pause(3);   % espera de 3 segundos
end