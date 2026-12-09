#pragma once

#include "glut.h"

#include <vector>
#include <memory>

class CVertex;
class CMaterial;
class CMatrix;

class CSkinMeshShader
{
public:
	CSkinMeshShader()
		: mpCombined(nullptr)
		, mpSkinOffset(nullptr)
		, mpTransform(nullptr)
		, mVertexBufferId(0)
		, mFrameSize(0)
	{
	}

	CSkinMeshShader(CMatrix* combinedMatrix, CMatrix* skinOffsetMatrix, size_t frameSize)
		: mpCombined(combinedMatrix)
		, mpSkinOffset(skinOffsetMatrix)
		, mpTransform(nullptr)
		, mVertexBufferId(0)
		, mFrameSize(frameSize)
	{
	}

	void Init(CMatrix* combinedMatrix, CMatrix* skinOffsetMatrix, size_t frameSize)
	{
		mpCombined = combinedMatrix;
		//mpSkinOffset = skinOffsetMatrix;
		mFrameSize = frameSize;
	}

	CMatrix*& Combined() { return mpCombined; }
	std::unique_ptr<CMatrix[]>& SkinOffset() { return mpSkinOffset; }
	std::unique_ptr<CMatrix[]>& Transform() { return mpTransform; }
	void SkinOffset(int size)
	{
		mpSkinOffset = std::make_unique<CMatrix[]>(size);
	}
	void Transform(int size)
	{
		mpTransform = std::make_unique<CMatrix[]>(size);
	}

	//void SetShader(CMaterial* material);
	//void Render();

	std::vector<CMaterial*>& Material() { return mvpMaterial; }
	std::vector<int>& MaterialVertexCount() { return mMaterialVertexCount; }

	GLuint& VertexBufferId() { return mVertexBufferId; }
	size_t& FrameSize() { return mFrameSize; }
	void FrameSize(int size) {
		mFrameSize = size;
		mpSkinOffset = std::make_unique<CMatrix[]>(size);
		mpTransform = std::make_unique<CMatrix[]>(size);
	}

	void BindBuffer(const std::vector<CVertex>& vertex);

private:
	CMatrix* mpCombined;	//CXCharacter
	std::unique_ptr<CMatrix[]> mpSkinOffset;	//CMesh
	std::unique_ptr<CMatrix[]> mpTransform;	//CMesh
	std::vector<CMaterial*> mvpMaterial;//CMesh
	//É}ÉeÉäÉAÉãñàÇÃñ êî
	std::vector<int> mMaterialVertexCount;	//CMesh
	GLuint mVertexBufferId;	//CMesh
	size_t mFrameSize;	//CModelX
};
