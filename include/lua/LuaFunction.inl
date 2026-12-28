
template <class A1> void LuaFunction::operator()(A1 a1) //2 | const char[]&, const int&
{
	getRef(); //4
	LuaState::pushValue(a1); //5
}

template <class A1, class A2> void LuaFunction::operator()(A1 a1, A2 a2) //10
{
	getRef(); //12
	LuaState::pushValue(a1); //13 | May be luaTable
	LuaState::pushValue(a2); //14 | May be string
}