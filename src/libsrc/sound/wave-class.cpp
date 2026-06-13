#include "wave-class.h"

WaveClass::WaveClass(): imageLen(0), resource(no), imageData(NULL)
{

}

WaveClass::WaveClass(const char* fileName) : imageLen(0), resource(no), imageData(NULL)
{
	create(fileName);
}

WaveClass::WaveClass(UINT uiResID, HMODULE hmod) : imageLen(0), resource(yes), imageData(NULL)
{
	create(uiResID, hmod);
}

WaveClass::~WaveClass()
{
	free();
}

Logical WaveClass::create(const char* fileName)
{
	if(resource)
	{
		fprintf(stderr, "WC: create called with resource flag for '%s'. Returning no.\n", fileName);
		return no;
	}

	free();
	resource = no;

	fprintf(stderr, "WC: Attempting fopen for '%s'\n", fileName);
	FILE *sndFile = fopen(fileName, "rb"); // Use "rb" for binary files
	if (!sndFile) {
		fprintf(stderr, "WC: fopen failed for '%s'. GetLastError: %d\n", fileName, GetLastError());
		return no;
	}
	fprintf(stderr, "WC: fopen succeeded for '%s'\n", fileName);

	fseek(sndFile, 0, SEEK_END);
	imageLen = ftell(sndFile);
	fprintf(stderr, "WC: ftell for '%s' returned imageLen: %ld\n", fileName, imageLen);
	fseek(sndFile, 0, SEEK_SET);

	if (imageLen <= 0) { // Handle empty or invalid file size
		fprintf(stderr, "WC: Invalid imageLen (%ld) for '%s'. Closing file.\n", imageLen, fileName);
		fclose(sndFile);
		return no;
	}
	
	imageData = new BYTE[imageLen];
	if(!imageData)
	{
		fprintf(stderr, "WC: new BYTE[%ld] failed for '%s'. GetLastError: %d\n", imageLen, fileName, GetLastError());
		fclose(sndFile);
		return no;
	}
	fprintf(stderr, "WC: Allocated %ld bytes for imageData for '%s'\n", imageLen, fileName);

	fprintf(stderr, "WC: Reading %ld bytes into imageData for '%s'\n", imageLen, fileName);
	size_t bytesRead = fread(imageData, 1, imageLen, sndFile);
	if (bytesRead != imageLen) {
		fprintf(stderr, "WC: fread failed for '%s'. Expected %ld bytes, read %ld. GetLastError: %d\n", fileName, imageLen, bytesRead, GetLastError());
		delete []imageData; // Clean up allocated memory
		imageData = NULL;
		fclose(sndFile);
		return no;
	}
	fprintf(stderr, "WC: fread succeeded for '%s'\n", fileName);
	
	fclose(sndFile);

	return yes;
}

Logical WaveClass::create(UINT uiResID, HMODULE hmod)
{
	free();

	resource = yes;
	HRSRC hresinfo;
	hresinfo = FindResource(hmod, MAKEINTRESOURCE(uiResID), "Wave");

	if(!hresinfo)
	{
		return no;
	}

	HGLOBAL memwave = LoadResource(hmod, hresinfo);

	if(memwave)
	{
		imageData = (BYTE*) LockResource(memwave);
		imageLen = SizeofResource(hmod, hresinfo);
	}

	return (imageData ? yes : no);
}

Logical WaveClass::isValid() const
{
	return imageData ? yes : no;
}

Logical WaveClass::free()
{
	if(imageData)
	{
		if(resource)
		{
			HGLOBAL memWave = GlobalHandle(imageData);

			if(memWave)
			{
				FreeResource(memWave);
			}
		}
		else
		{
			delete []imageData;
		}

		imageData = NULL;
		imageLen = 0;
		return yes;
	}
	return no;
}

Logical WaveClass::play(Logical async, Logical looped) const
{
	if(!isValid())
	{
		return no;
	}

	return PlaySound((LPCSTR)imageData, NULL, SND_MEMORY | SND_NODEFAULT | (async ? SND_ASYNC :  SND_SYNC) | (looped ? (SND_LOOP | SND_ASYNC) : 0));
}

Logical WaveClass::getFormat(WAVEFORMATEX& format) const
{
	if(!isValid())
	{
		return no;
	}

	CMMMemoryIOInfo mmioInfo((HPSTR) imageData, imageLen);
	CMMIO mmio(mmioInfo);

	CMMTypeChunk mmckParent('W', 'A', 'V', 'E');
	mmio.Descend(mmckParent, MMIO_FINDRIFF);

	CMMIdChunk mmckSubChunk('f', 'm', 't', ' ');

	mmio.Descend(mmckSubChunk, mmckParent, MMIO_FINDCHUNK);
	mmio.Read((HPSTR)&format, sizeof(WAVEFORMATEX));
	mmio.Ascend(mmckSubChunk);

	return yes;
}

DWORD WaveClass::getDataLen() const
{
	if(!isValid())
	{
		return (DWORD)0;
	}

	CMMMemoryIOInfo mmioInfo((HPSTR) imageData, imageLen);
	CMMIO mmio(mmioInfo);

	CMMTypeChunk mmckParent('W', 'A', 'V', 'E');
	mmio.Descend(mmckParent, MMIO_FINDRIFF);

	CMMIdChunk mmckSubChunk('d', 'a', 't', 'a');

	mmio.Descend(mmckSubChunk, mmckParent, MMIO_FINDCHUNK);
	return mmckSubChunk.cksize;
}

DWORD WaveClass::getData(BYTE*& waveData, DWORD maxLen) const
{
	if(!isValid())
	{
		return (DWORD)0;
	}

	CMMMemoryIOInfo mmioInfo((HPSTR) imageData, imageLen);
	CMMIO mmio(mmioInfo);

	CMMTypeChunk mmckParent('W', 'A', 'V', 'E');
	mmio.Descend(mmckParent, MMIO_FINDRIFF);

	CMMIdChunk mmckSubChunk('d', 'a', 't', 'a');
	mmio.Descend(mmckSubChunk, mmckParent, MMIO_FINDCHUNK);

	DWORD lenToCopy = mmckSubChunk.cksize;

	if(waveData == NULL)
	{
		waveData = (BYTE*)GlobalLock(GlobalAlloc(GMEM_MOVEABLE, lenToCopy));
	}
	else if(maxLen < lenToCopy)
	{
		lenToCopy = maxLen;
	}

	if(waveData)
	{
		mmio.Read((HPSTR)waveData, lenToCopy);
	}

	return lenToCopy;
}
