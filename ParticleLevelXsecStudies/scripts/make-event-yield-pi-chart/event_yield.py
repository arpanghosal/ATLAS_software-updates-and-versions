import matplotlib.pyplot as plt

# Data to plot
labels = ['tty_prod', 'tty_dec', 'h-fake', 'e-fake', 'other-y', 'Wy', 'Lep-fake', 'Wty']
sizes = [12348.08, 13879.29, 3538.95, 6860.50, 2545.74, 2676.52, 467.78, 1166.73]
colors = ['#ff9999','#66b3ff','#99ff99','#ffcc99', '#ffb3b3', '#c2c2f0', '#b3ffb3', '#ffdf99']
 
fig1, ax1 = plt.subplots()
ax1.pie(sizes, colors = colors, labels=labels, startangle=90, shadow = True, explode = (0.1, 0, 0, 0, 0.0, 0, 0, 0), radius = 1.2, autopct = '%1.1f%%')
 
#draw circle
centre_circle = plt.Circle((0,0),0.70,fc='white')
fig = plt.gcf()
fig.gca().add_artist(centre_circle)
 
# Equal aspect ratio ensures that pie is drawn as a circle
ax1.axis('equal')  
plt.tight_layout()
plt.show()
plt.save("event_yield_pi_chart.pdf")

