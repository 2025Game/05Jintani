#pragma once
#include "CShader.h"

#include <vector>

class CModelX;
class CMatrix;
class CMesh;
class CMaterial;
class CSkinMeshShader;

class CShaderPointLight : public CShader
{
public:
	CShaderPointLight();
	~CShaderPointLight() {};
	void Load();
	//ï`âÊèàóù
	void Render(CMesh* mesh
		, const CMatrix* skin_matrix
		, int skin_matrix_size);
	void SetShader(CMaterial* material);
	void Render(CModelX* model, CMesh* mesh, CMatrix* pCombinedMatrix);
	void Render(CSkinMeshShader* ms);
private:
	CMatrix* mpCombined;	//CXCharacter
	CMatrix* mpSkinOffset;	//CModelX
	GLuint mBufferedId;		//CModelX
	std::vector<CMaterial*> mvpMaterial;	//CModelX
};
