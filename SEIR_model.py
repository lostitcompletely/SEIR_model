import matplotlib.pyplot as plt
import numpy as np
from scipy.integrate import solve_ivp

plt.style.use('bmh')

# Function to compute derivatives from SEIR equations
def SEIR(t,y,R0=10,B=1,sig=1):
    N = 1
    sig = 1
    gam = B/R0
    s,e,i,r = y[0]/N, y[1]/N, y[2]/N, y[3]/N
    dsdt = -B*i*s
    dedt = B*i*s - sig*e
    didt = sig*e - gam*i
    drdt = gam*i
    return dsdt, dedt, didt, drdt

# Set a number of time points for the solution to be evaluated over
times = np.arange(0,100,0.01)

# Using user input to set parameters default parameters are also defined
R0 = 10
B = 1
sig = 1
R0_in = input('Enter value of R_0 (press ENTER for default value): ')
if R0_in == '':
    eq = solve_ivp(SEIR, [0, 100], [0.99, 0.01, 0.0, 0.0], t_eval=times)
else:
    R0 = float(R0_in)
    B_in = input('Enter value of B (press ENTER for default value): ')
    if B_in == '':
        eq = solve_ivp(SEIR, [0, 100], [0.99, 0.01, 0.0, 0.0], args=(R0,), t_eval=times)
    else:
        B = float(B_in)
        sig_in = input('Enter value of sigma (press ENTER for default value): ')
        if sig_in == '':
            sig = 1
            eq = solve_ivp(SEIR, [0, 100], [0.99, 0.01, 0.0, 0.0], args=(R0, B), t_eval=times)
        else:
            sig = float(sig_in)
            eq = solve_ivp(SEIR, [0, 100], [0.99, 0.01, 0.0, 0.0], args=(R0, B, sig), t_eval=times)

# Plotting results
plt.plot(eq.t,eq.y[0],label='susceptible')
plt.plot(eq.t,eq.y[1],label='exposed')
plt.plot(eq.t,eq.y[2],label='infected')
plt.plot(eq.t,eq.y[3],label='recovered')
plt.xlabel('Time (days)')
plt.ylabel('Proportion of Population')
plt.legend()
plt.title(f'SEIR model with $R_0$={R0}, $\\beta$={B} and $\sigma$={sig}')
plt.show()
