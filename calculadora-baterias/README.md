# Calculadora de Bancos de Baterías (C++)

Programa de consola que dimensiona un banco de baterías de 12 V para un sistema de respaldo (UPS / inversor) a partir de la carga y la autonomía deseada.

## Entradas
1. Tipo de carga: Watts o VA (con factor de potencia)
2. Valor de la carga
3. Voltaje del sistema DC (múltiplo de 12 V)
4. Minutos de autonomía deseados
5. Eficiencia del inversor (%)
6. Profundidad de descarga DoD (%)
7. Temperatura ambiente (°C)
8. Tecnología: AGM/Gel (k = 1.12) o Abierta/Tubular (k = 1.25)
9. Factor de envejecimiento 1.25 (opcional)

## Proceso
- Corriente DC = (W / eficiencia) / V banco
- Descargas menores a 3 h: corrección por Peukert (referencia C20)
- Corrección por temperatura: −0.8 % por °C bajo 25 °C (mínimo 20 %)
- Selección de batería comercial (7 a 255 Ah) y bancos en paralelo

## Salidas
Capacidad requerida, batería seleccionada, baterías en serie/paralelo, total de unidades, capacidad instalada, autonomía real y rango del cargador (10 %–20 % de la capacidad). Incluye advertencias por más de 3 bancos en paralelo, corriente > 150 A y temperatura > 30 °C.

## Ejemplo
1000 W, 24 V, 30 min, 90 % eficiencia, 80 % DoD, 25 °C, AGM, con envejecimiento →
2 baterías 12 V / 55 Ah en serie, autonomía real ≈ 30.8 min, cargador 5.5–11 A.
