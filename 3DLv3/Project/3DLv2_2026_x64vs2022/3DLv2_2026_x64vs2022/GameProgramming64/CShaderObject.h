#pragma once

#include "glut.h"

#include <vector>
#include <memory>

class CShader;
class CShaderMesh;
class CMaterial;
class CMatrix;
class CModel;
class CModelX;

//
//			CShaderObject
//				| Combined
//	CShader -> CShaderMesh <- CModel/CModelX -> CMesh -> CVertex
//	|Render		| SkinOffset, Transform
//
class CShaderObject
{
public:
	CShaderObject()
		: mpCombined(nullptr)
//		, mpTransform(nullptr)
	{
	}

	CShaderObject(CMatrix* combinedMatrix, size_t frameSize)
		: mpCombined(combinedMatrix)
//		, mpTransform(nullptr)
	{
//		mpTransform = std::make_unique<CMatrix[]>(frameSize);
	}

	void Init(CShader* shader, CModel* model, CMatrix* combined, size_t frameSize);
	void Init(CShader* shader, CModelX* model);

	void Init(CMatrix* combinedMatrix, size_t frameSize)
	{
		mpCombined = combinedMatrix;
//		mpTransform = std::make_unique<CMatrix[]>(frameSize);
	}

	CMatrix*& Combined() { return mpCombined; }


//	void Material(CMaterial* material);
	virtual void Render();

	std::vector<std::shared_ptr<CShaderMesh*>>& ShaderMesh() { return mvpShaderMesh; }

private:
	std::vector<std::shared_ptr<CShaderMesh*>> mvpShaderMesh;	//CShaderMesh
	CMatrix* mpCombined;	//CXCharacter
//	std::unique_ptr<CMatrix[]> mpTransform;	//CMesh
};
