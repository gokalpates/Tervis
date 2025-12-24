        #version 460 core

        #define kAntialiasing 2.0
        
        layout(location=0) in vec4 aPositionSize;
        layout(location=1) in vec4 aColor;
        
        layout(push_constant) uniform PushConstants
        {
        	mat4 ViewProjection;
            vec2 Viewport;
        } PushConstant;
        
        layout(location=0) out noperspective float EdgeDistance;
        layout(location=1) out noperspective float Size;
        layout(location=2) out smooth vec4 Color;
        
        void main() 
        {
        	Color = aColor.abgr; // swizzle to correct endianness
        	Color.a *= smoothstep(0.0, 1.0, aPositionSize.w / kAntialiasing);
        	Size = max(aPositionSize.w, kAntialiasing);
        	gl_Position = PushConstant.ViewProjection * vec4(aPositionSize.xyz, 1.0);
        }