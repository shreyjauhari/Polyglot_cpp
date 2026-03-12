import tkinter as tk

window = tk.Tk()
window.title("My First GUI")
window.geometry("300x150")

label = tk.Label(window, text="Hello World!", font=("Arial",16))
label.pack(pady=40)

window.mainloop()
