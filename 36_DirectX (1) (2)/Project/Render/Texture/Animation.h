#pragma once

class Animation
{
public:
	Animation(wstring file, UINT frameX, UINT frameY, UINT nFrames = 0, float updateTime = 0.1f);
	Animation(vector<Frame*> frames, float updateTime = 0.1f);
	// Constructor for shared frames (won't delete frames in destructor)
	Animation(const vector<Frame*>& frames, float updateTime, bool ownsFrames);
	~Animation();

	void Update();
	void Render();

	void Play();
	void Stop();

	void SetAll(bool isLoop = true);
	void SetPart(int start, int end, bool isLoop = true);
	void SetIndex(vector<UINT> indices, bool isLoop = true);

	void SetEndEvent(function<void()> EndEvent) { this->EndEvent = EndEvent; }

	Vector2 Size() { return actions[0]->Size(); }
	Vector2 GetCurSize() { return actions[curPlayIndex]->Size(); }


private:
	vector<Frame*>  frames;
	vector<Frame*> actions;

	float updateTime = 0.0f;
	float  frameTime = 0.0f;
	float   playTime = 0.0f;

	bool isLoop = true;
	bool isPlay = true;
	bool ownsFrames = true;  // If false, frames are shared and won't be deleted

	UINT curPlayIndex = 0;

	function<void()> EndEvent = nullptr;
};
