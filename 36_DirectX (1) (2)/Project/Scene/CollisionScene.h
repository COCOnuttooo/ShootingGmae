#pragma once

class CollisionScene : public Scene
{
public:
	CollisionScene();
	~CollisionScene();

	virtual void Update() override;
	virtual void Render() override;

	bool Collision(Transform* owner);

private:
	vector<Collider*> colliders;
};