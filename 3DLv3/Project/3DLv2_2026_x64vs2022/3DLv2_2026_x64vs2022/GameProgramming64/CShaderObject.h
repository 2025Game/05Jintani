#pragma once

#include "glut.h"

#include <vector>
#include <memory>

class CShaderMesh;
class CMaterial;
class CMatrix;

class CShaderObject
{
public:
	CShaderObject()
		: mpCombined(nullptr)
		, mpTransform(nullptr)
	{
	}

	CShaderObject(CMatrix* combinedMatrix, size_t frameSize)
		: mpCombined(combinedMatrix)
		, mpTransform(nullptr)
	{
		mpTransform = std::make_unique<CMatrix[]>(frameSize);
	}

	void Init(CMatrix* combinedMatrix, size_t frameSize)
	{
		mpCombined = combinedMatrix;
		mpTransform = std::make_unique<CMatrix[]>(frameSize);
	}

	CMatrix*& Combined() { return mpCombined; }
	std::unique_ptr<CMatrix[]>& Transform() { return mpTransform; }
	void Transform(int size)
	{
		mpTransform = std::make_unique<CMatrix[]>(size);
	}

	virtual void Render();

	std::vector<CShaderMesh*>& ShaderMesh() { return mvpShaderMesh; }

private:
	std::vector<CShaderMesh*> mvpShaderMesh;	//CShaderMesh
	CMatrix* mpCombined;	//CXCharacter
	std::unique_ptr<CMatrix[]> mpTransform;	//CMesh
};
