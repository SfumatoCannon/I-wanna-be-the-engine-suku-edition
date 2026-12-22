#pragma once
#include <suku_draw/paint_layer.h>
#include <suku_foundation/suku_type.h>
#include <map>
#include <memory>
#include <suku_foundation/suku_string.h>
#include "suku_core_concepts.h"
#include <suku_draw/bitmap.h>
#include <suku_sounds/suku_sounds.h>
#include <suku_draw/brush.h>
#include "camera.h"

namespace suku
{
	class Object;
	class RoomPool;
	class ObjectCollisionPool;

	class RectangleShape;
	class TilePack;

	template<suku_object... Obj> struct Exclude { }; // wrapper for Room::getObjectList

	class Room
	{
	public:
		Camera camera;

		Room();
		Room(unsigned int _width, unsigned int _height);
		virtual ~Room() = default;

		void loadFromJtoolData(std::string_view _data);
		//void loadFromJtoolFile(String _url);

		unsigned int getWidth() { return width_; }
		unsigned int getHeight() { return height_; }

		Typecode getRoomId() const { return id_; }
		const String& getName() const { return name_; }
		PaintLayer& getDisplayLayer() { return displayLayer; }

		bool isSavable(); // should define a room with ROOM_SAVABLE(T) macro if you want to save the room automatically

		template<suku_object Obj> Obj* getObject();
		template<suku_object Obj> Obj* getObject(std::function<bool(Obj*)> _condition);

		template<suku_object Obj> std::list<Obj*> getObjectList();
		//template<suku_object Obj, typename ExcludeType = Exclude<>> std::list<Obj*> getObjectList();

		Object* findObj(Typecode _kindId, size_t _pos);

		template<suku_object Obj> Obj* append(std::shared_ptr<Obj> _objectPointer);
		template<suku_object Obj> std::shared_ptr<Obj> create(Obj&& _object);
		template<suku_object Obj, typename ... Args> std::shared_ptr<Obj> create(Args&&... args);
		template<suku_object ... Objs> void create(Objs&&... _objects);
		template<suku_object Obj> void createFill(Obj _object,
			float _fillwidth, float _fillheight, float _footx, float _footy);
		template<suku_object Obj> std::shared_ptr<Obj> createCenter(Obj _object);
		template<suku_object Obj, suku_object ... ObjNext> void createCenter(Obj _firstobject, ObjNext... _objectnext);
		template<suku_object Obj> void createCenterFill(Obj _object,
			float _fillwidth, float _fillheight, float _footx, float _footy);

		void remove(Object* _object);
		void destroy(Object* _object);
		void removeImmediately(Object* _object);
		void destroyImmediately(Object* _object);

		void setObjectRevisePriority(Object* _object, double _newId);
		void setObjectUpdatePriority(Object* _object, double _newId);
		void setObjectRecheckPriority(Object* _object, double _newId);
		void setObjectPaintPriority(Object* _object, double _newId);
		void setObjectPaintLayer(Object* _object, PaintLayer* _paintLayer);

		template<suku_object Obj = Object> Obj* getCrashedObject(Object* _sourceObj);
		template<suku_object Obj = Object> std::list<Obj*> getCrashedObjectList(Object* _sourceObj);

		void enter();
		void restart();

		virtual void onEnter();
		virtual void onRestart() {}
		virtual void onStart() {}
		virtual void onSave();
		virtual void onPaintStart() {}
		virtual void onPaintStart(PaintLayer& _layer) { _layer.clear(); if (&_layer == &displayLayer) paintBackground(); }
		virtual void onPaintEnd() {}
		virtual void onPaintEnd(PaintLayer& _layer) {}
		virtual void onUpdateStart() {}
		virtual void onUpdateEnd() {}

		long double getClock() { return clock_; }

		void update();
		RenderBitmap paintOnLayer(PaintLayer& _layer);
		RenderBitmap paintOnLayer(PaintLayer& _layer, float _frameOffsetRate);
		void paint();
		void paint(float _frameOffsetRate);

		void pause(Object* _controllerObject);
		void resume();

		bool hasBGM() const { return hasBGM_; }
		void setBGM(Sound* _bgm);
		void setBGM(Sound& _bgm) { setBGM(&_bgm); }
		Sound* getBGM() const { return bgm_; }

		void setBackground(Bitmap _background);
		void setBackground(Color _color);

		void setTilePack(TilePack& _tilepack);
		void addTilePack(TilePack& _tilepack);
		void removeTilePack(TilePack& _tilepack);
	private:
		friend class RoomPool;

		unsigned int width_;
		unsigned int height_;

		Typecode id_;
		String name_;
		std::map<Typecode, std::list<std::shared_ptr<Object>>> objectPointerArray_;
		std::unique_ptr<ObjectCollisionPool> collisionPool_;
		std::map<double, std::list<std::shared_ptr<Object>>> preUpdateArray_;
		std::map<double, std::list<std::shared_ptr<Object>>> updateArray_;
		std::map<double, std::list<std::shared_ptr<Object>>> postUpdateArray_;
		std::map<PaintLayer*, std::map<double, std::list<std::shared_ptr<Object>>>> paintArray_;
		template<suku_object Obj> void createObjectList();
		std::shared_ptr<Object> findObjectSharedPtr(Object* _object);

		bool isUpdatePaused_ = false;
		Object* updateControllerObject_ = nullptr;

		bool hasBGM_ = false;
		Sound* bgm_ = nullptr;

		bool hasBackground_ = false;
		std::unique_ptr<Brush> backgroundBrush_ = nullptr;
		std::unique_ptr<RectangleShape> backgroundShape_ = nullptr;
		void paintBackground();
	protected:
		long double clock_ = 0.0;

		PaintLayer displayLayer;

		real backgroundOffsetX = 0.0;
		real backgroundOffsetY = 0.0;
	};
}

#include "room.inl"