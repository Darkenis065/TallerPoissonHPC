import sys
import numpy as np
import matplotlib.pyplot as plt

def plot_wireframe(data_file, output_image):
    try:
        data = np.loadtxt(data_file)
        if data.size == 0:
            return
    except Exception as e:
        print(f"Error reading {data_file}: {e}")
        return

    x = data[:, 0]
    y = data[:, 1]
    z = data[:, 2]

    # Assume a square grid
    N = int(np.sqrt(len(x)))
    if N*N != len(x):
        # Fallback to unique values
        Nx = len(np.unique(x))
        Ny = len(np.unique(y))
        if Nx*Ny != len(x):
            print(f"Could not reshape grid for {data_file}")
            return
        X = x.reshape((Nx, Ny))
        Y = y.reshape((Nx, Ny))
        Z = z.reshape((Nx, Ny))
    else:
        X = x.reshape((N, N))
        Y = y.reshape((N, N))
        Z = z.reshape((N, N))

    fig = plt.figure()
    ax = fig.add_subplot(111, projection='3d')
    ax.plot_wireframe(X, Y, Z, color='red')
    ax.set_xlabel('X')
    ax.set_ylabel('Y')
    ax.set_zlabel('T(x,y)')
    ax.set_title('Solucion de Ecuacion de Poisson')

    plt.savefig(output_image)
    plt.close()

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python plot.py <data_file.dat> <output_image.png>")
        sys.exit(1)
    plot_wireframe(sys.argv[1], sys.argv[2])
