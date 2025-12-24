        #version 460 core

        layout(lines) in;
        layout(triangle_strip, max_vertices = 4) out;
        
        layout(push_constant) uniform PushConstants
        {
        	mat4 ViewProjection;
            vec2 Viewport;
        } PushConstant;
        
        layout(location=0) in noperspective float EdgeDistance[];
        layout(location=1) in noperspective float Size[];
        layout(location=2) in smooth vec4 Color[];
        
        layout(location=0) out noperspective float oEdgeDistance;
        layout(location=1) out noperspective float oSize;
        layout(location=2) out smooth vec4 oColor;
        
        void main() 
        {
        	vec2 pos0 = gl_in[0].gl_Position.xy / gl_in[0].gl_Position.w;
        	vec2 pos1 = gl_in[1].gl_Position.xy / gl_in[1].gl_Position.w;
        	
        	vec2 dir = pos0 - pos1;
        	dir = normalize(vec2(dir.x, dir.y * PushConstant.Viewport.y / PushConstant.Viewport.x));
        	vec2 tng0 = vec2(-dir.y, dir.x);
        	vec2 tng1 = tng0 * Size[1] / PushConstant.Viewport;
        	tng0 = tng0 * Size[0] / PushConstant.Viewport;
        	
        	gl_Position = vec4((pos0 - tng0) * gl_in[0].gl_Position.w, gl_in[0].gl_Position.zw); 
        	oEdgeDistance = -Size[0];
        	oSize = Size[0];
        	oColor = Color[0];
        	EmitVertex();
        	
        	gl_Position = vec4((pos0 + tng0) * gl_in[0].gl_Position.w, gl_in[0].gl_Position.zw);
        	oColor = Color[0];
        	oEdgeDistance = Size[0];
        	oSize = Size[0];
        	EmitVertex();
        	
        	gl_Position = vec4((pos1 - tng1) * gl_in[1].gl_Position.w, gl_in[1].gl_Position.zw);
        	oEdgeDistance = -Size[1];
        	oSize = Size[1];
        	oColor = Color[1];
        	EmitVertex();
        	
        	gl_Position = vec4((pos1 + tng1) * gl_in[1].gl_Position.w, gl_in[1].gl_Position.zw);
        	oColor = Color[1];
        	oSize = Size[1];
        	oEdgeDistance = Size[1];
        	EmitVertex();
        }