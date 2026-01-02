#version 460 core

uniform vec4 backgroundColor;

uniform vec2 position;
uniform vec2 scale;
uniform vec2 sizeFix;

in vec2 fragUV;
in vec2 fragPos;
in vec2 boxPos;

out vec4 fragColor;

layout(std140, binding=0) uniform GUIElementInformation {
		vec4 primaryColor;
		vec4 secondaryColor;
		vec4 borderColor;
		vec2 gradientStart;

		float borderThickness;
  float gradientStep;
		float gradientDistance;

		bool gradientX;
		bool gradientY;
		bool manhattan;
		bool borderEnable;
};


uniform sampler2D texTarget;
uniform bool useTexture;


bool outsideOf(vec2 pos, vec2 bottomLeft, vec2 topRight) {
		return pos.x < bottomLeft.x || pos.y < bottomLeft.y || pos.x > topRight.x || pos.y > topRight.y;
}



void main() {
		if (useTexture == true) {
				fragColor = texture(texTarget, fragUV);
		} else {
				float mixAmount = 0.f;
				vec2 distTo = boxPos;

				if (gradientX) {
						distTo.x = gradientStart.x;
				}
				if (gradientY) {
						distTo.y = gradientStart.y;
				}
				if (manhattan)
						mixAmount = abs(distTo.x - boxPos.x) + abs(distTo.y - boxPos.y);
				else
						mixAmount = distance(boxPos, distTo);

				if (gradientStep > 0) {
						mixAmount = gradientStep * floor(mixAmount / gradientStep);
				}

				mixAmount /= gradientDistance;

				fragColor = mix(primaryColor, secondaryColor, clamp(mixAmount, 0.0f, 1.0f));
		}
		

		if (borderEnable) {
				vec2 thickness = sizeFix * borderThickness;

				if (outsideOf(fragPos, position - scale + thickness, position + scale - thickness)) {
						fragColor = mix(fragColor, borderColor, 1 - fragColor.w + borderColor.w);
				}
		}
}