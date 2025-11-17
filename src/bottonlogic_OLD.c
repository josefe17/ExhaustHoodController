void initProccessing()
{
    awaitRelease = true;
    multiple = false;
    multipleWith1 = false;
    multipleWith2 = false;
    multipleWith3 = false;
    multipleWith4 = false;
    channel1ShortPress = false;
    channel2ShortPress = false;
    channel3ShortPress = false;
    channel4ShortPress = false;
    channel1LongPress = false;
    channel2LongPress = false;
    channel3LongPress = false;
    channel4LongPress = false;
}

void proccessPresses()
{    
    if (allAreReleased())
    {
        awaitRelease = false;
    }
    if (!awaitRelease)
    {
        if (!channel1IsUnique() || !channel2IsUnique() || !channel3IsUnique() || !channel4IsUnique())
        {
            multiple = true;
        }
        if (channel1IsShortPressed())
        {
            channel1ShortPress = true;
            multipleWith1 = true;
        }
        if (channel1IsLongPressed())
        {
            channel1LongPress = true;
            multipleWith1 = true;
        }
        if (channel2IsShortPressed())
        {
            channel2ShortPress = true;
            multipleWith2 = true;
        }
        if (channel2IsLongPressed())
        {
            channel2LongPress = true;
            multipleWith2 = true;
        }
        if (channel3IsShortPressed())
        {
            channel3ShortPress = true;
            multipleWith3 = true;
        }
        if (channel3IsLongPressed())
        {
            channel3LongPress = true;
            multipleWith3 = true;
        }
        if (channel4IsShortPressed())
        {
            channel4ShortPress = true;
            multipleWith4 = true;
        }
        if (channel4IsLongPressed())
        {
            channel4LongPress = true;
            multipleWith4 = true;
        }
        if (multiple)
        {
            if (channel1CheckValidMultiple() && channel2CheckValidMultiple()  && channel3CheckValidMultiple()  && channel4CheckValidMultiple())
            {
                processMultiple();
                multiple = false;
                multipleWith1 = false;
                multipleWith2 = false;
                multipleWith3 = false;
                multipleWith4 = false;
                awaitRelease = true;
            }
        else
        {
            processSingle();
            awaitRelease = true;
        }
    }
}

boolean channel1IsUnique()
{
    if (channel1.currentCount >= MULTIPLE_MINIMUM_THRESHOLD_TO_START && 
        (channel2.currentCount > 0 || channel3.currentCount > 0 || channel4.currentCount > 0))
    {
      multipleWith1 = true;
    }
    return multipleWith1;    
}

boolean channel2IsUnique()
{
    if (channel2.currentCount >= MULTIPLE_MINIMUM_THRESHOLD_TO_START && 
        (channel1.currentCount > 0 || channel3.currentCount > 0 || channel4.currentCount > 0))
    {
      multipleWith2 = true;
    }
    return multipleWith2;    
}
        
boolean channel3IsUnique()
{
    if (channel3.currentCount >= MULTIPLE_MINIMUM_THRESHOLD_TO_START && 
        (channel1.currentCount > 0 || channel2.currentCount > 0 || channel4.currentCount > 0))
    {
      multipleWith3 = true;
    }
    return multipleWith3;    
}  

boolean channel4IsUnique()
{
    if (channel4.currentCount >= MULTIPLE_MINIMUM_THRESHOLD_TO_START && 
        (channel1.currentCount > 0 || channel2.currentCount > 0 || channel3.currentCount > 0))
    {
      multipleWith4 = true;
    }
    return multipleWith4;    
}

boolean channel1CheckValidMultiple()
{
    return !(multipleWith1 && !channel1ShortPress && !channel1LongPress);
}

boolean channel2CheckValidMultiple()
{
    return !(multipleWith2 && !channel2ShortPress && !channel2LongPress);
} 

boolean channel3CheckValidMultiple()
{
    return !(multipleWith3 && !channel3ShortPress && !channel3LongPress);
} 

boolean channel4CheckValidMultiple()
{
    return !(multipleWith4 && !channel4ShortPress && !channel4LongPress);
} 

boolean channel1IsShortPressed()
{
    return (channel1.CurrentCount == 0 && channel1.lastCount >= MINIMUM_COUNT_FOR_SHORT_PRESS && channel1.lastCount < MAXIMUM_COUNT_FOR_SHORT_PRESS)    
}

boolean channel2IsShortPressed()
{
    return (channel2.CurrentCount == 0 && channel2.lastCount >= MINIMUM_COUNT_FOR_SHORT_PRESS && channel2.lastCount < MAXIMUM_COUNT_FOR_SHORT_PRESS)    
}

boolean channel3IsShortPressed()
{
    return (channel3.CurrentCount == 0 && channel3.lastCount >= MINIMUM_COUNT_FOR_SHORT_PRESS && channel3.lastCount < MAXIMUM_COUNT_FOR_SHORT_PRESS)    
}

boolean channel4IsShortPressed()
{
    return (channel4.CurrentCount == 0 && channel4.lastCount >= MINIMUM_COUNT_FOR_SHORT_PRESS && channel4.lastCount < MAXIMUM_COUNT_FOR_SHORT_PRESS)    
}

boolean channel1IsLongPressed()
{
    return (channel1.CurrentCount >= MINIMUM_COUNT_FOR_LONG_PRESS)    
}

boolean channel2IsLongPressed()
{
    return (channel2.CurrentCount >= MINIMUM_COUNT_FOR_LONG_PRESS)    
}

boolean channel3IsLongPressed()
{
    return (channel3.CurrentCount >= MINIMUM_COUNT_FOR_LONG_PRESS)    
}

boolean channel4IsLongPressed()
{
    return (channel4.CurrentCount >= MINIMUM_COUNT_FOR_LONG_PRESS)    
}

boolean allAreReleased()
{
    return (channel1.currentCount == && channel2.currentCount == 0 && channel3.currentCount == 0 && channel4.currentCount == 0)
}
