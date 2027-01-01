#include "Shape.h"
#include "ShapeDrawer.h"
#include "NewOpcodes.h"
#include "game_sa\rw\skeleton.h"
#include <math.h>

// 0D40=8,draw_2d_shape_type %3d% texture %4d% numVerts %2d% pVerts %1d% vertexAlpha %5d% srcBlend %6d% dstBlend %7d% _unused %8d%
// 0D40: draw_2d_shape_type PRIMTYPETRIFAN texture 0@ numVerts 4 pVerts 1@ vertexAlpha 0 srcBlend 2 dstBlend 2 priority 0
// SCR: DRAW_SHAPE
OpcodeResult WINAPI Shape::DrawShape(CScriptThread* thread)
{
	OpcodeParams params(thread, 8);
	int numVerts;
	unsigned int type, texture, pVerts, vertexAlpha, srcBlend, dstBlend, unused;
	params >> type >> texture >> numVerts >> pVerts >> vertexAlpha >> srcBlend >> dstBlend >> unused;
	
	RwD3D9Vertex *vertices = NewOpcodes::GetVertexArray(pVerts);
	unsigned int capacity = NewOpcodes::GetVertexArrayCapacity(pVerts);
	
	// invalid arguments
	if(!vertices || !capacity || numVerts < 1 || (unsigned int)numVerts > capacity)
	{
		params << orFalse;
		return OR_CONTINUE;
	}

	if(shapeDrawer.DrawShapeThisFrame(type, (unsigned int)numVerts, vertexAlpha, srcBlend, dstBlend, (RwTexture *)texture, vertices))
		params << orTrue;
	else
		params << orFalse;
	return OR_CONTINUE;
}

// 0D41=14,set_vertices %1d% vertex %2d% xyz %5d% %6d% %7d% rhw %8d% RGBA %9d% %10d% %11d% %12d% uv %13d% %14d% invertX %3d% invertY %4d%
// 0D41: set_vertices 0@ vertex 1 xyz 0.0 0.0 0.0 rhw 3.33 RGBA 255 255 255 255 uv 0.0 0.0 screenX false screenY true
// SCR: SETUP_SHAPE_VERTEX
OpcodeResult WINAPI Shape::SetShapeVertex(CScriptThread* thread)
{
	OpcodeParams params(thread, 14);
	unsigned int pVerts, r, g, b, a, invX, invY;
	int vertex;
	RwV3d posn;
	float rhw, u, v;
	params >> pVerts >> vertex >> posn >> rhw >> r >> g >> b >> a >> u >> v >> invX >> invY;
	CRGBA color(r, g, b, a);

	if(invX)
	{
		posn.x = (float)RsGlobal.maximumWidth - posn.x;
		u = 1.0f - u;
	}
	if(invY)
	{
		posn.y = (float)RsGlobal.maximumHeight - posn.y;
		v = 1.0f - v;
	}
	
	RwD3D9Vertex *vertices = NewOpcodes::GetVertexArray(pVerts);
	unsigned int capacity = NewOpcodes::GetVertexArrayCapacity(pVerts);

	// invalid arguments
	if(!vertices || !capacity || vertex < 1 || (unsigned int)vertex > capacity)
	{
		params << orFalse;
		return OR_CONTINUE;
	}

	shapeDrawer.SetupShapeVertex(&vertices[vertex - 1], posn, u, v, rhw, color);
	params << orTrue;
	return OR_CONTINUE;
}

// 0D45=5,rotate_2d_vertices_shape %1d% numVerts %2d% aroundXY %3d% %4d% angle %5d%
// 0D45: rotate_2d_vertices_shape 0@ numVerts 4 aroundXY 1@ 2@ angle 90.0
// SCR: ROTATE_SHAPE_VERTICES
OpcodeResult WINAPI Shape::RotateShapeVertices(CScriptThread* thread)
{
	OpcodeParams params(thread, 5);
	float x, y, xc, yc, a, _sin, _cos;
	unsigned int vertices;
	int numVerts;
	params >> vertices >> numVerts >> xc >> yc >> a;
	a /= 57.2957795f;

	RwD3D9Vertex *rwVerts = NewOpcodes::GetVertexArray(vertices);
	unsigned int capacity = NewOpcodes::GetVertexArrayCapacity(vertices);

	// invalid arguments
	if(!rwVerts || !capacity || numVerts < 1 || (unsigned int)numVerts > capacity)
	{
		params << orFalse;
		return OR_CONTINUE;
	}
	
	_sin = sin(a);
	_cos = cos(a);
	while(numVerts > 0)
	{
		x = rwVerts->x;
		y = rwVerts->y;
		rwVerts->x = xc + (x - xc) * _cos + (y - yc) * _sin;
		rwVerts->y = yc - (x - xc) * _sin + (y - yc) * _cos;
		rwVerts++;
		numVerts--;
	}
	params << orTrue;
	return OR_CONTINUE;
}