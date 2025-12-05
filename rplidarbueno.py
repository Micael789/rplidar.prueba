from rplidar import RPLidar, RPLidarException
import numpy as np
import matplotlib.pyplot as plt
import time

PORT = "COM5"

lidar = RPLidar(PORT)
lidar.start_motor()

print("INICIANDO ESCANEO EN MOVIMIENTO...\n")

xs = []
ys = []
zs = []

def reset_lidar():
    try: lidar.stop()
    except: pass
    time.sleep(0.1)
    try: lidar.clear_input()
    except: pass
    time.sleep(0.1)

try:
    while True:
        try:
            for scan in lidar.iter_scans():

                for q, angle, distance in scan:
                    if distance > 300 and distance < 4000 and q > 0:

                        # Convertir a XY (mm)
                        x = distance * np.cos(np.radians(angle))
                        y = distance * np.sin(np.radians(angle))

                        xs.append(x)
                        ys.append(y)
                        zs.append(distance)

                print(f"Puntos totales: {len(xs)}")

                # ---- Graficar cada vuelta ----
                plt.clf()
                plt.scatter(xs, ys, c=zs, s=5, cmap='viridis')
                plt.title("Mapa del entorno (colores = distancia)")
                plt.xlabel("X (mm)")
                plt.ylabel("Y (mm)")
                plt.axis("equal")
                plt.colorbar(label="Distancia (mm)")
                plt.pause(0.01)

        except RPLidarException as e:
            print("⚠️ Error → Recuperando:", e)
            reset_lidar()
            continue

except KeyboardInterrupt:
    print("\nDeteniendo...")

finally:
    lidar.stop()
    lidar.stop_motor()
    lidar.disconnect()