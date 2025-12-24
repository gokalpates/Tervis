        #version 460 core

        layout(location=0) in float EdgeDistance;
        layout(location=1) in float Size;
        layout(location=2) in vec4 Color;
        
        layout(location=0) out vec4 fResult;
        
        void main() 
        {
        	fResult = Color;
        }