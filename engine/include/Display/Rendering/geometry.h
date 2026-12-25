#pragma once

#include "Core/math.h"

namespace Display {
	namespace Rendering {
		namespace Geometery {
			struct GPUVertex {
				float location[3];
				float color[4];
			};

			struct CPUVertex {
				Core::Math::SVector3F location;
				Core::Math::SRGBA color;

				static GPUVertex toGPU(const CPUVertex& toConvert) {
					return GPUVertex{
						{
							toConvert.location.x,
							toConvert.location.y,
							toConvert.location.z
						},
						{
							toConvert.color.r(),
							toConvert.color.g(),
							toConvert.color.b(),
							toConvert.color.a()
						}
					};
				}
				
				GPUVertex toGPU() const {
					return toGPU(*this);
				}
			};
		}
	}
}