        #version 460 core

        #define kAntialiasing 2.0
        
        layout(location=0) in noperspective float EdgeDistance;
        layout(location=1) in noperspective float Size;
        layout(location=2) in smooth vec4 Color;
        
        layout(location=0) out vec4 fResult;
        
        void main() 
        {
        	fResult = Color;
        	float d = abs(EdgeDistance) / Size;
        	d = smoothstep(1.0, 1.0 - (kAntialiasing / Size), d);
        	fResult.a *= d;
        }