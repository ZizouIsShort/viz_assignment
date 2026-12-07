<div align="center">
  <img src="https://github.com/user-attachments/assets/6d64ec3d-f05b-4370-9b20-de4ae91c001d" width="48%" />
  <img src="https://github.com/user-attachments/assets/6feb355a-1ce9-4965-8dcd-33bc021d5086" width="48%" />
</div>


we take 3 inputs (points file, texture(png or jpg) and width)
run command is ./spline_extrude points.txt texture.png 1.0
compile command is g++ -std=c++17 main.cpp glad.o -o spline_extrude \
  -Iinclude -I/usr/local/include -I/opt/homebrew/include \
  -L/usr/local/lib -L/opt/homebrew/lib \
  -lglfw3 \
  -framework OpenGL -framework Cocoa -framework IOKit -framework CoreFoundation -framework QuartzCore
(using macOS)

NOTE : w key toggles between wireframe and textured view

- simple explanation is that we basically take the input points points and then we find intermediate points using the eqn : P(t)=\frac12[2P_1+(P_2-P_0)t+(2P_0-5P_1+4P_2-P_3)t^2+(-P_0+3P_1-3P_2+P_3)t^3]

- now connecting 2 control points using these intermediate points gives us a smooth curve 
- we generate artificial points using this eqn : P_{n+1}=2P_n-P_{n-1} for the spline to start and end smoothly 
- then with the help of tangents we find out from any given point as to which direction we are traveling in
- we find the normalized vector that gives us the direction across to draw the ribbon
- now with the center points and the ribbon width we plot points on either side 
    - P_{\text{left}}=P_i+N_i\frac{W}{2}
    - P_{\text{right}}=P_i-N_i\frac{W}{2}
- we find arc length for distance between consecutive points : d_i=\sqrt{(x_i-x_{i-1})^2+(y_i-y_{i-1})^2}
