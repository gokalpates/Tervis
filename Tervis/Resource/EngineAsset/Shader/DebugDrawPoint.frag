        #version 460 core
        
        #define kAntialiasing 2.0
        
        layout(location=0) in float EdgeDistance;
        layout(location=1) in float Size;
        layout(location=2) in vec4 Color;
        
        layout(location=0) out vec4 fResult;
        
        void main() 
        {
        	fResult = Color;
        	float d = length(gl_PointCoord.xy - vec2(0.5));
        	d = smoothstep(0.5, 0.5 - (kAntialiasing / Size), d);
        	fResult.a *= d;
        }