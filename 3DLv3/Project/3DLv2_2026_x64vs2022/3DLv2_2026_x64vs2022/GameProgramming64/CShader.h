#ifndef SHADER_HPP
#define SHADER_HPP

#include "glut.h"

class CShaderMesh;
class CMatrix;
class CMaterial;

class CShader {
private:
	GLuint mProgram;
	GLint compiled;
	GLint linked;
	bool readFile(GLuint program, GLuint shader, const char *file);
public:
	CShader();
	CShader(const char* vertexPath, const char*  flagPath);
	~CShader();
	bool Load(const char* vertexPath, const char*  flagPath);
	void Enable();
	void Disable();
	GLuint GetProgram() {
		return mProgram;
	}
	virtual void Material(CMaterial* material);
	virtual void Render(CShaderMesh* shaderMesh, CMatrix* Combined);
};
#endif