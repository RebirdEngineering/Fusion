#include <lang/Event.h>
#include <lang/Mutex.h>

namespace lang
{
namespace event
{

static Event<void(std::function<void()>)> RUN; //10

Link::Link(const std::function<Status(Link*, Status)>& func) : //12
	m_changeStatus(func),
	m_status(DISCONNECTED)
{
}

Link::~Link()
{
	disconnect(); //20
}

void Link::connect()
{
	m_status = m_changeStatus(this, CONNECTED); //25
}

void Link::disconnect()
{
	m_status = m_changeStatus(this, DISCONNECTED); //30
}

namespace
{
	static Mutex s_mutex; //40
	static size_t nextEvent; //41
	static std::vector<std::pair<float, std::function<void()>>> s_staging; //42
	static std::vector<std::pair<float, std::function<void()>>> s_queue; //43
}

namespace detail
{
	event_id_t getNextID() //48
	{
		static event_id_t id; //50
		return id++;
	}

	void addQueue(float delay, std::function<void()> const& event) //54
	{
		Mutex::Lock lock(s_mutex); //56
		s_staging.push_back(std::make_pair(delay, event));
	}

	void destructLink(Link* link) //60 | Supposed to set DESTRUCTED | TODO
	{
		delete link;
	}
}

void process(float dt) //66 | TODO
{
	//P(Link) link = listen(RUN, std::function<void(float))(process(dt))); //68 operator()
	//
	//Mutex::Lock(&s_mutex);
	//operator(); //90
}

void clearEvents() //Present in RCSSDK but unused.
{
	s_queue.clear();
	s_staging.clear();
	nextEvent = 0;
}

}
}