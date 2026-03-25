import matplotlib.pyplot as plt
import numpy as np
from scipy.integrate import solve_ivp

def SEIR(t,y):
    B = 1
    N = 1
    sig = 1
    gam = 0.1
    s,e,i,r = y[0]/N, y[1]/N, y[2]/N, y[3]/N
    dsdt = -B*i*s
    dedt = B*i*s - sig*e
    didt = sig*e - gam*i
    drdt = gam*i
    return dsdt, dedt, didt, drdt

times = np.arange(0,100,0.01)
eq = solve_ivp(SEIR, [0, 100], [0.99, 0.01, 0.0, 0.0], t_eval=times)
plt.plot(eq.t,eq.y[0])
plt.plot(eq.t,eq.y[1])
plt.plot(eq.t,eq.y[2])
plt.plot(eq.t,eq.y[3])
plt.show()
