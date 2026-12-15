#pragma once

#include "glut.h"

#include <vector>
#include <memory>

class CVertex;
class CMaterial;
class CMatrix;
class CShader;
class CModel;
class CMesh;

class CShaderMesh
{
public:
	CShaderMesh()
		: mpShader(nullptr)
		, mpSkinOffset(nullptr)
		, mpTransform(nullptr)
		, mVertexBufferId(0)
		, mFrameSize(0)
	{
	}

	CShaderMesh(CShader* shader)
		: mpShader(shader)
		, mpSkinOffset(nullptr)
		, mpTransform(nullptr)
		, mVertexBufferId(0)
		, mFrameSize(0)
	{
	}

	CShader*& Shader() { return mpShader; }

	std::unique_ptr<CMatrix[]>& SkinOffset() { return mpSkinOffset; }
	void SkinOffset(int size)
	{
		mpSkinOffset = std::make_unique<CMatrix[]>(size);
	}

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

	void CreateVertexBuffer(CModel* model);
	void CreateVertexBuffer(CMesh* mesh);

	std::unique_ptr<CMatrix[]>& Transform() { return mpTransform; }
	void Transform(int size)
	{
		mpTransform = std::make_unique<CMatrix[]>(size);
	}

private:
	CShader* mpShader;	//CShader
	size_t mFrameSize;	//CModelX
	std::unique_ptr<CMatrix[]> mpSkinOffset;	//CMesh
	std::unique_ptr<CMatrix[]> mpTransform;	//CMesh
	GLuint mVertexBufferId;	//CMesh
	//マテリアル
	std::vector<CMaterial*> mvpMaterial;//CMesh
	//マテリアル毎の面数
	std::vector<int> mMaterialVertexCount;	//CMesh
};
